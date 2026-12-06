#!/bin/bash
# Uninstall script for cix-noe-sdk
# - Purges packages (not just remove) so the next install.sh "pre-installed" check
#   does not trip on leftover config files.
# - Tracks failures and reports a truthful summary at the end.

set -o pipefail

BOLD_RED='\033[1;31m'
YELLOW='\033[1;33m'
GREEN='\033[0;32m'
RESET='\033[0m'

FAILED_PKGS=()

usage() {
    cat <<- USAGE
Usage: ./uninstall.sh [OPTIONS]

Uninstall the cix-noe-sdk: purge cix-* deb packages and remove the pip
packages installed by their postinst scripts.

Options:
  -h, --help    Show this help message and exit.
USAGE
}

# Parse arguments. Any unrecognized option is rejected rather than silently
# ignored, so a typo never falls through to an unintended uninstall.
while [[ $# -gt 0 ]]; do
    case "$1" in
        -h|--help)
            usage
            exit 0
            ;;
        *)
            echo -e "${BOLD_RED}Unknown option: $1${RESET}" >&2
            echo "" >&2
            usage >&2
            exit 1
            ;;
    esac
done

# Purge a package only if it appears in dpkg with any state (including 'rc').
purge_if_present() {
    local pkg="$1"
    if dpkg-query -W -f='${Status}' "$pkg" 2>/dev/null | grep -qE '^(install|deinstall|purge|hold) '; then
        echo "Purging $pkg ..."
        if ! sudo apt-get purge -y "$pkg"; then
            FAILED_PKGS+=("$pkg")
        fi
    fi
}

echo -e "${GREEN}Uninstall cix-noe-sdk:${RESET}"
echo ""

sudo -v || { echo "sudo authentication failed" >&2; exit 1; }

# Uninstall pip packages installed by cix-ai-engine / cix-noe-umd / cix-mnn postinst scripts.
# These postinsts run as root, so the wheels live in the root site-packages and
# must be uninstalled with sudo. On Debian 13 / PEP 668 systems pip needs
# --break-system-packages to touch the system Python; pass it when supported.
PIP_FLAGS=()
if sudo pip3 install --help 2>/dev/null | grep -q -- '--break-system-packages'; then
    PIP_FLAGS+=(--break-system-packages)
fi
for pypkg in noe_engine mnn_engine cix_engine libnoe MNN; do
    if sudo pip3 show "$pypkg" >/dev/null 2>&1; then
        sudo pip3 uninstall -y "${PIP_FLAGS[@]}" "$pypkg" || FAILED_PKGS+=("pip:$pypkg")
    fi
done

# Remove deb packages (order: dependents first).
purge_if_present cix-ai-test
purge_if_present cix-ai-engine
purge_if_present cix-llama-cpp
purge_if_present cix-mnn
purge_if_present cix-noe-umd
purge_if_present cix-npu-umd
# Legacy cix-npu-driver debs may not have removed their DKMS source tree; purge
# the package first, then explicitly clean up any leftover /usr/src/aipu-* dirs.
purge_if_present cix-npu-driver
purge_if_present cix-npu-driver-dkms
purge_if_present cix-viplite-driver-dkms

# Remove DKMS source trees left behind by legacy cix-npu-driver packages whose
# maintainer scripts did not delete /usr/src/aipu-*. Without this cleanup, the
# current cix-npu-driver-dkms package fails to install because dpkg refuses to
# overwrite the existing directory.
for legacy_dkms_dir in /usr/src/aipu-*; do
    if [[ -d "$legacy_dkms_dir" ]]; then
        echo "Removing leftover NPU DKMS source directory: $legacy_dkms_dir"
        if ! sudo rm -rf "$legacy_dkms_dir"; then
            FAILED_PKGS+=("legacy-dkms:$legacy_dkms_dir")
        fi
    fi
done

sudo ldconfig

echo ""
if [[ ${#FAILED_PKGS[@]} -eq 0 ]]; then
    echo -e "${GREEN}cix-noe-sdk uninstalled successfully${RESET}"
else
    echo -e "${BOLD_RED}cix-noe-sdk uninstallation completed with errors:${RESET}"
    for p in "${FAILED_PKGS[@]}"; do
        echo -e "  ${BOLD_RED}- ${p}${RESET}"
    done
    exit 1
fi
