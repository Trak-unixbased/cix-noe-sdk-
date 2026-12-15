#!/usr/bin/env bash
# ==============================================================================
# install.sh — Installateur refactorisé et optimisé pour cix-noe-sdk
# Cibles :
#   - Orange Pi 6 Plus (SoC CIX CD8180 / P1, 32 Go RAM) — Stack complète NPU+CPU
#   - Orange Pi 5 / 5 Plus (SoC Rockchip RK3588, 32 Go RAM) — Mode CPU/GPU only
# OS : Ubuntu 26.04 LTS (aarch64), Linux Kernel 7.x, Python 3.14 / GCC 15
# ==============================================================================

set -euo pipefail

# Couleurs (désactivées si sortie non-TTY)
if [[ -t 1 ]]; then
    BOLD_RED='\033[1;31m'
    YELLOW='\033[1;33m'
    GREEN='\033[0;32m'
    CYAN='\033[0;36m'
    RESET='\033[0m'
else
    BOLD_RED='' YELLOW='' GREEN='' CYAN='' RESET=''
fi

SCRIPT_DIR="$(cd "$(dirname "$(readlink -f "$0")")" && pwd)"
cd "$SCRIPT_DIR"

# Options par défaut
DRY_RUN=false
FORCE_INSTALL=false
SKIP_DKMS=false
CPU_ONLY=false
AUTO_PATCH_POSTINST=true
TARGET_SOC="auto"

FAILED_PKGS=()
SKIPPED_PKGS=()
TMP_PATCH_DIR=""
SUDO_KEEPALIVE_PID=""

log_info()  { echo -e "${CYAN}[INFO]${RESET} $*"; }
log_ok()    { echo -e "${GREEN}[OK]${RESET} $*"; }
log_warn()  { echo -e "${YELLOW}[WARN]${RESET} $*" >&2; }
log_err()   { echo -e "${BOLD_RED}[ERROR]${RESET} $*" >&2; }

cleanup() {
    if [[ -n "${SUDO_KEEPALIVE_PID:-}" ]]; then
        kill "$SUDO_KEEPALIVE_PID" 2>/dev/null || true
    fi
    if [[ -n "${TMP_PATCH_DIR:-}" && -d "$TMP_PATCH_DIR" ]]; then
        rm -rf "$TMP_PATCH_DIR"
    fi
}
trap cleanup EXIT INT TERM

usage() {
    cat <<'USAGE'
Usage: ./install.sh [OPTIONS]

Installe le cix-noe-sdk (paquets .deb cix-*) dans l'ordre des dépendances
sur Ubuntu 26.04 LTS (aarch64) / Kernel 7.x.

Options:
  -t, --target <auto|cix|rk3588>  Force le profil matériel (défaut: auto).
      --cpu-only                  N'installe pas le driver NPU DKMS ni les UMD NPU/NOE.
      --skip-dkms                 Ignore l'installation du module noyau DKMS (ex: aipu.ko déjà intégré).
      --no-patch-postinst         Désactive la correction auto des postinst dash/bash.
  -f, --force                     Poursuit même si cix-ai-engine est déjà installé (upgrade/réparation).
  -n, --dry-run                   Affiche les actions sans rien modifier sur le système.
  -h, --help                      Affiche cette aide et quitte.
USAGE
}

while [[ $# -gt 0 ]]; do
    case "$1" in
        -t|--target)
            [[ $# -lt 2 ]] && { log_err "Option $1 requiert un argument (auto|cix|rk3588)"; exit 1; }
            TARGET_SOC="$2"
            shift 2
            ;;
        --cpu-only)
            CPU_ONLY=true
            SKIP_DKMS=true
            shift
            ;;
        --skip-dkms)
            SKIP_DKMS=true
            shift
            ;;
        --no-patch-postinst)
            AUTO_PATCH_POSTINST=false
            shift
            ;;
        -f|--force)
            FORCE_INSTALL=true
            shift
            ;;
        -n|--dry-run)
            DRY_RUN=true
            shift
            ;;
        -h|--help)
            usage
            exit 0
            ;;
        *)
            log_err "Option inconnue : $1"
            usage >&2
            exit 1
            ;;
    esac
done

# ------------------------------------------------------------------------------
# 1. Vérification architecture et détection du SoC
# ------------------------------------------------------------------------------
ARCH="$(uname -m)"
if [[ "$ARCH" != "aarch64" ]]; then
    log_err "Architecture non supportée : ${ARCH}. Ce script cible aarch64 (arm64)."
    log_info "Sur x86_64, utilisez host_tools/*.whl ou la procédure de cross-compilation du README.md."
    exit 1
fi

detect_soc() {
    local compat=""
    if [[ -r /proc/device-tree/compatible ]]; then
        compat="$(tr '\0' ' ' < /proc/device-tree/compatible 2>/dev/null || true)"
    fi
    local acpi_npu=""
    if [[ -d /sys/bus/acpi/devices ]]; then
        acpi_npu="$(ls /sys/bus/acpi/devices 2>/dev/null | grep -E 'CIXH4000|CIX' || true)"
    fi

    if [[ "$compat" == *"cix,sky1"* || "$compat" == *"cd8180"* || "$compat" == *"cix"* || -n "$acpi_npu" ]]; then
        echo "cix"
    elif [[ "$compat" == *"rockchip,rk3588"* || "$compat" == *"rk3588"* ]]; then
        echo "rk3588"
    else
        echo "unknown"
    fi
}

if [[ "$TARGET_SOC" == "auto" ]]; then
    TARGET_SOC="$(detect_soc)"
fi

case "$TARGET_SOC" in
    cix)
        log_ok "SoC détecté : CIX CD8180 / P1 (Orange Pi 6 Plus) — Mode complet NPU Zhouyi + CPU."
        ;;
    rk3588)
        log_warn "SoC détecté : Rockchip RK3588 (Orange Pi 5 / 5 Plus)."
        log_warn "Le RK3588 utilise un RKNPU2 (non compatible avec le NPU ArmChina Zhouyi de CIX)."
        log_warn "Bascule automatique en mode --cpu-only (exclusion de DKMS/cix-npu-umd/cix-noe-umd)."
        CPU_ONLY=true
        SKIP_DKMS=true
        ;;
    unknown)
        log_warn "SoC non identifié automatiquement. Passage en mode --cpu-only par sécurité."
        log_warn "Utilisez '--target cix' pour forcer l'installation complète sur CIX CD8180."
        CPU_ONLY=true
        SKIP_DKMS=true
        ;;
    *)
        log_err "Cible invalide : ${TARGET_SOC} (attendu : auto, cix ou rk3588)."
        exit 1
        ;;
esac

KERNEL_REL="$(uname -r)"
KERNEL_MAJOR="${KERNEL_REL%%.*}"
log_info "Noyau actif : ${KERNEL_REL} (majeur: ${KERNEL_MAJOR}) | OS : $(. /etc/os-release 2>/dev/null && echo "${PRETTY_NAME:-Ubuntu}")"

# ------------------------------------------------------------------------------
# 2. Vérification pré-installation existante
# ------------------------------------------------------------------------------
if dpkg-query -W -f='${Status}' cix-ai-engine 2>/dev/null | grep -qx "install ok installed"; then
    if [[ "$FORCE_INSTALL" == false ]]; then
        log_err "Une installation existante de cix-ai-engine est détectée."
        log_info "Lancez ./uninstall.sh au préalable ou relancez avec --force."
        exit 1
    else
        log_warn "cix-ai-engine déjà installé — poursuite forcée (--force)."
    fi
fi

# ------------------------------------------------------------------------------
# 3. Authentification sudo + keepalive
# ------------------------------------------------------------------------------
if [[ "$DRY_RUN" == false ]]; then
    sudo -v || { log_err "Échec d'authentification sudo."; exit 1; }
    (
        while true; do
            sudo -n true 2>/dev/null || exit 0
            sleep 60
        done
    ) &
    SUDO_KEEPALIVE_PID=$!
fi

run_cmd() {
    if [[ "$DRY_RUN" == true ]]; then
        echo -e "${YELLOW}[DRY-RUN]${RESET} $*"
        return 0
    fi
    "$@"
}

# Environnement APT/Python sûr pour Ubuntu 26.04 LTS (PEP 668 + non-interactif)
export DEBIAN_FRONTEND=noninteractive
export PIP_BREAK_SYSTEM_PACKAGES=1

# ------------------------------------------------------------------------------
# 4. Patch défensif des scripts postinst (dash vs bash) dans les .deb locaux
# ------------------------------------------------------------------------------
prepare_deb() {
    local deb_path="$1"
    if [[ "$AUTO_PATCH_POSTINST" == false ]]; then
        echo "$deb_path"
        return 0
    fi

    local postinst_content=""
    postinst_content="$(dpkg-deb -I "$deb_path" postinst 2>/dev/null || true)"
    if [[ -z "$postinst_content" ]]; then
        echo "$deb_path"
        return 0
    fi

    # Détecte un shebang #!/bin/sh combiné à une syntaxe bash [[ ... ]]
    local first_line
    first_line="$(printf '%s\n' "$postinst_content" | head -n 1)"
    if [[ "$first_line" == "#!/bin/sh"* ]] && printf '%s\n' "$postinst_content" | grep -qE '\[\[|source '; then
        if [[ "$DRY_RUN" == true ]]; then
            log_warn "[DRY-RUN] Patcherait postinst (#!/bin/sh -> #!/bin/bash) pour $(basename "$deb_path")"
            echo "$deb_path"
            return 0
        fi
        [[ -z "$TMP_PATCH_DIR" ]] && TMP_PATCH_DIR="$(mktemp -d /tmp/cix-noe-patch.XXXXXX)"
        local workdir="${TMP_PATCH_DIR}/$(basename "$deb_path" .deb)"
        local out_deb="${TMP_PATCH_DIR}/$(basename "$deb_path")"
        mkdir -p "$workdir"
        dpkg-deb -R "$deb_path" "$workdir"
        sed -i '1s|^#!/bin/sh|#!/bin/bash|' "${workdir}/DEBIAN/postinst"
        chmod 0755 "${workdir}/DEBIAN/postinst"
        dpkg-deb --root-owner-group -b "$workdir" "$out_deb" >/dev/null
        log_warn "Patch appliqué sur postinst (dash->bash) : $(basename "$deb_path")"
        echo "$out_deb"
        return 0
    fi

    echo "$deb_path"
}

# ------------------------------------------------------------------------------
# 5. Fonction d'installation atomique de paquets .deb via APT
# ------------------------------------------------------------------------------
install_deb() {
    local glob="$1"
    local optional="${2:-false}"

    local old_nullglob
    old_nullglob=$(shopt -p nullglob || true)
    shopt -s nullglob
    local matched=( $glob )
    eval "$old_nullglob"

    if [[ ${#matched[@]} -eq 0 ]]; then
        if [[ "$optional" == true ]]; then
            log_warn "Aucun paquet optionnel trouvé pour '${glob}' — ignoré."
            SKIPPED_PKGS+=("$glob")
            return 0
        fi
        log_err "Aucun fichier .deb ne correspond à '${glob}' dans ${SCRIPT_DIR}"
        FAILED_PKGS+=("$glob")
        return 1
    fi

    local install_targets=()
    local f prepared
    for f in "${matched[@]}"; do
        prepared="$(prepare_deb "$f")"
        # APT requiert un chemin absolu ou commençant par ./
        [[ "$prepared" != /* && "$prepared" != ./* ]] && prepared="./${prepared}"
        install_targets+=("$prepared")
    done

    log_info "Installation de : ${matched[*]}"
    if [[ "$DRY_RUN" == true ]]; then
        echo -e "${YELLOW}[DRY-RUN]${RESET} sudo env DEBIAN_FRONTEND=noninteractive PIP_BREAK_SYSTEM_PACKAGES=1 apt-get install -y --no-install-recommends ${install_targets[*]}"
        return 0
    fi

    local rc=0
    sudo env DEBIAN_FRONTEND=noninteractive PIP_BREAK_SYSTEM_PACKAGES=1 \
        apt-get install -y --no-install-recommends --allow-downgrades "${install_targets[@]}" || rc=$?

    if [[ $rc -ne 0 ]]; then
        log_warn "apt-get a retourné ${rc} pour ${glob} ; tentative de réparation (install -f + dpkg --configure -a)..."
        sudo env DEBIAN_FRONTEND=noninteractive PIP_BREAK_SYSTEM_PACKAGES=1 apt-get install -f -y || true
        sudo env DEBIAN_FRONTEND=noninteractive PIP_BREAK_SYSTEM_PACKAGES=1 dpkg --configure -a || true
    fi

    # Vérification stricte de l'état final
    local pkg status local_failed=0
    for f in "${matched[@]}"; do
        pkg="$(dpkg-deb -f "$f" Package 2>/dev/null || true)"
        [[ -z "$pkg" ]] && continue
        status="$(dpkg-query -W -f='${Status}' "$pkg" 2>/dev/null || true)"
        if [[ "$status" != "install ok installed" ]]; then
            log_err "Le paquet ${pkg} n'est pas installé correctement (état : ${status:-inconnu})"
            FAILED_PKGS+=("$pkg")
            local_failed=1
        else
            log_ok "Installé : ${pkg}"
        fi
    done

    return "$local_failed"
}

# ------------------------------------------------------------------------------
# 6. Vérification et installation des en-têtes noyau (Kernel 7.x compatible)
# ------------------------------------------------------------------------------
ensure_kernel_headers() {
    local build_dir="/lib/modules/${KERNEL_REL}/build"
    if [[ -f "${build_dir}/Makefile" ]]; then
        log_ok "En-têtes noyau déjà présents pour ${KERNEL_REL} (${build_dir})"
        return 0
    fi

    log_info "Recherche des en-têtes pour le noyau ${KERNEL_REL}..."

    # 1) Tentative directe via APT (Ubuntu 26.04 générique / CIX / Armbian)
    if apt-cache show "linux-headers-${KERNEL_REL}" >/dev/null 2>&1; then
        log_info "Installation via APT : linux-headers-${KERNEL_REL}"
        run_cmd sudo apt-get install -y --no-install-recommends "linux-headers-${KERNEL_REL}"
        [[ "$DRY_RUN" == true || -f "${build_dir}/Makefile" ]] && return 0
    fi

    # 2) Fallback sur paquet local dans /opt/ ou dans le dossier du script
    local header_deb=""
    header_deb="$(find /opt "$SCRIPT_DIR" -maxdepth 2 -type f \
        \( -name "linux-headers-${KERNEL_REL}*.deb" -o -name "linux-headers-*cix*.deb" \) \
        2>/dev/null | head -n 1 || true)"

    if [[ -n "$header_deb" ]]; then
        log_info "Paquet d'en-têtes trouvé : ${header_deb}"
        run_cmd sudo apt-get install -y "$header_deb" || true
        if [[ "$DRY_RUN" == true || -f "${build_dir}/Makefile" ]]; then
            return 0
        fi
    fi

    log_err "Impossible de trouver les en-têtes pour le noyau actif (${KERNEL_REL})."
    log_err "Vérifiez : ls -la /lib/modules/${KERNEL_REL}/build"
    return 1
}

# ------------------------------------------------------------------------------
# 7. Mise à jour APT et pré-requis de base
# ------------------------------------------------------------------------------
log_info "Mise à jour des index APT..."
if ! run_cmd sudo apt-get update; then
    log_warn "apt-get update a échoué (mode hors-ligne ou dépôt indisponible). Poursuite avec le cache local."
fi

BASE_DEPS=(python3-pip python3-venv python3-numpy ca-certificates)
if [[ "$SKIP_DKMS" == false ]]; then
    BASE_DEPS+=(dkms build-essential bc flex bison libelf-dev)
fi

log_info "Installation des pré-requis APT : ${BASE_DEPS[*]}"
if ! run_cmd sudo env DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends "${BASE_DEPS[@]}"; then
    log_warn "Certains pré-requis APT n'ont pas pu être installés ; les étapes suivantes peuvent échouer."
fi

# ------------------------------------------------------------------------------
# 8. Installation des composants SDK dans l'ordre des dépendances
# ------------------------------------------------------------------------------
if [[ "$SKIP_DKMS" == false ]]; then
    if ensure_kernel_headers; then
        install_deb "cix-*-driver-dkms_*.deb" || true
    else
        FAILED_PKGS+=("linux-headers-${KERNEL_REL}")
        log_err "DKMS ignoré faute d'en-têtes noyau valides pour ${KERNEL_REL}."
    fi
else
    log_info "Étape DKMS ignorée (--skip-dkms ou mode --cpu-only)."
    SKIPPED_PKGS+=("cix-*-driver-dkms")
fi

if [[ "$CPU_ONLY" == false ]]; then
    # Drivers user-mode NPU / NOE (CIX CD8180 uniquement)
    install_deb "cix-npu-umd_*.deb" || true
    install_deb "cix-noe-umd_*.deb" || true
else
    log_info "Drivers NPU/NOE CIX ignorés (mode --cpu-only / RK3588)."
    SKIPPED_PKGS+=("cix-npu-umd" "cix-noe-umd")
fi

# Backends d'inférence (MNN et llama.cpp)
install_deb "cix-mnn_*.deb" || true
install_deb "cix-llama-cpp_*.deb" || true

# Moteur AI et suite de tests
if [[ "$CPU_ONLY" == false ]]; then
    install_deb "cix-ai-engine_*.deb" || true
    install_deb "cix-ai-test_*.deb" true || true
else
    # Sur RK3588, cix-ai-engine peut dépendre de cix-noe-umd : on le traite en optionnel
    log_warn "cix-ai-engine et cix-ai-test ignorés en mode --cpu-only (dépendent de libnoe)."
    SKIPPED_PKGS+=("cix-ai-engine" "cix-ai-test")
fi

# Actualisation du cache des bibliothèques dynamiques
run_cmd sudo ldconfig

# ------------------------------------------------------------------------------
# 9. Vérification du périphérique NPU (CIX CD8180) et résumé final
# ------------------------------------------------------------------------------
if [[ "$CPU_ONLY" == false && "$DRY_RUN" == false ]]; then
    if [[ -e /dev/aipu ]]; then
        log_ok "Périphérique NPU CIX détecté : /dev/aipu"
    else
        log_warn "/dev/aipu absent. Chargez le module (sudo modprobe aipu) ou redémarrez."
    fi
fi

echo ""
if [[ ${#SKIPPED_PKGS[@]} -gt 0 ]]; then
    log_info "Paquets ignorés (${TARGET_SOC}) : ${SKIPPED_PKGS[*]}"
fi

if [[ ${#FAILED_PKGS[@]} -eq 0 ]]; then
    log_ok "Installation de cix-noe-sdk terminée avec succès (${TARGET_SOC})."
else
    log_err "Installation de cix-noe-sdk terminée avec des erreurs :"
    for p in "${FAILED_PKGS[@]}"; do
        echo -e "  ${BOLD_RED}- ${p}${RESET}"
    done
    log_warn "Diagnostic : dpkg -l | grep cix- && dkms status && sudo apt-get install -f"
fi

echo ""
echo "Note : les fichiers host_tools/*.whl (compilateur NOE) sont destinés à une machine x86_64."
echo "       Installez-les dans un venv sur votre poste de dev : pip3 install host_tools/<wheel>"
echo ""

[[ ${#FAILED_PKGS[@]} -eq 0 ]] || exit 1
