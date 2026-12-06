#!/bin/bash
# Install script for cix-noe-sdk
# - Resolves missing apt deps automatically (e.g. python3-pip) via `apt-get install -f`
# - Tracks per-package failures and reports a truthful summary at the end

set -o pipefail

BOLD_RED='\033[1;31m'
YELLOW='\033[1;33m'
GREEN='\033[0;32m'
RESET='\033[0m'

# Always run relative to the script's own directory so .deb globs resolve correctly.
SCRIPT_DIR="$(cd "$(dirname "$(readlink -f "$0")")" && pwd)"
cd "$SCRIPT_DIR"

FAILED_PKGS=()

# Install one or more .deb files matching the given glob.
# Records the glob in FAILED_PKGS on any error (missing file, dpkg failure that
# `apt-get install -f` could not repair, etc.).
install_deb() {
    local glob="$1"
    local files=( $glob )
    if [[ ! -e "${files[0]}" ]]; then
        echo -e "${BOLD_RED}ERROR: no .deb matched '${glob}' in ${SCRIPT_DIR}${RESET}"
        FAILED_PKGS+=("$glob")
        return 1
    fi

    sudo dpkg -i "${files[@]}"
    local rc=$?
    if [[ $rc -ne 0 ]]; then
        # Most common cause here is unmet apt dependencies (e.g. python3-pip).
        # Let apt resolve them, then dpkg --configure the leftovers.
        echo -e "${YELLOW}dpkg returned ${rc} for ${glob}; attempting 'apt-get install -f' to resolve dependencies...${RESET}"
        sudo apt-get install -f -y
        sudo dpkg --configure -a
    fi

    # Always verify the final state. The function returns non-zero iff any
    # matched package failed to reach "install ok installed" — this keeps the
    # return code, FAILED_PKGS, and the final summary in sync.
    local f pkg status
    local local_failed=0
    for f in "${files[@]}"; do
        pkg=$(dpkg-deb -f "$f" Package 2>/dev/null)
        [[ -z "$pkg" ]] && continue
        status=$(dpkg-query -W -f='${Status}' "$pkg" 2>/dev/null)
        if [[ "$status" != "install ok installed" ]]; then
            echo -e "${BOLD_RED}ERROR: package ${pkg} is not properly installed (status: ${status:-unknown})${RESET}"
            FAILED_PKGS+=("$pkg")
            local_failed=1
        fi
    done
    return $local_failed
}

usage() {
    cat <<- USAGE
Usage: ./install.sh [OPTIONS]

Install the cix-noe-sdk: install the cix-* deb packages (DKMS driver, NPU/NOE
user-mode drivers, MNN/llama.cpp backends, AI engine and test suite) in
dependency order. Run uninstall.sh first if a pre-installed image is detected.

Options:
  -h, --help    Show this help message and exit.
USAGE
}

# Parse arguments. Any unrecognized option is rejected rather than silently
# ignored, so a typo never falls through to an unintended install.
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

# Strict detection of a pre-installed OS image (only "install ok installed" counts).
if dpkg-query -W -f='${Status}' cix-ai-engine 2>/dev/null | grep -q "install ok installed"; then
    echo -e "${BOLD_RED}Pre-installed OS image detected, please run uninstall.sh first!${RESET}"
    exit 1
fi

echo -e "${GREEN}Install cix-noe-sdk:${RESET}"
echo ""

# Prime sudo once up front so we don't get a password prompt mid-install.
sudo -v || { echo "sudo authentication failed" >&2; exit 1; }

# Pre-install known apt-level dependencies of the deb packages.
# Doing this here avoids the dpkg "leaving unconfigured" path entirely.
sudo apt-get update -y || true
sudo apt-get install -y python3-pip || \
    echo -e "${YELLOW}WARNING: failed to install python3-pip; postinst pip steps may fail${RESET}"

# Install DKMS driver (requires linux headers)
INSTALLED_HEADER=$(dpkg-query -W -f='${Package} ${Status}\n' 'linux-headers-*-cix-build-generic' 2>/dev/null \
    | awk '$2=="install" && $3=="ok" && $4=="installed" {print $1; exit}')
if [[ -n "$INSTALLED_HEADER" ]]; then
    echo "$INSTALLED_HEADER is already installed"
    HAS_LINUX_HEADERS=true
else
    echo "linux-headers-*-cix-build-generic is not installed"
    HEADER_DEB=$(find /opt/ -name "linux-headers-next-cix_*.deb" 2>/dev/null | head -n 1)
    if [[ -n "$HEADER_DEB" ]]; then
        echo "Found linux headers package: $HEADER_DEB"
        sudo dpkg -i "$HEADER_DEB" || sudo apt-get install -f -y
        HDR_PKG=$(dpkg-deb -f "$HEADER_DEB" Package 2>/dev/null)
        if [[ -n "$HDR_PKG" ]] && dpkg-query -W -f='${Status}' "$HDR_PKG" 2>/dev/null \
                | grep -q "install ok installed"; then
            HAS_LINUX_HEADERS=true
        else
            echo -e "${BOLD_RED}ERROR: $HEADER_DEB did not install cleanly${RESET}"
            FAILED_PKGS+=("${HDR_PKG:-$HEADER_DEB}")
            HAS_LINUX_HEADERS=false
        fi
    else
        echo "No linux headers package found in /opt/"
        HAS_LINUX_HEADERS=false
    fi
fi

if [[ "$HAS_LINUX_HEADERS" == true ]]; then
    sudo apt-get install -y dkms
    install_deb "cix-*-driver-dkms_*.deb"
else
    echo -e "${BOLD_RED}ERROR: Linux headers are required for DKMS driver installation${RESET}"
    exit 1
fi

# Install NPU/NOE user-mode drivers (postinst handles pip install of Python bindings)
install_deb "cix-npu-umd_*.deb"
install_deb "cix-noe-umd_*.deb"

# Install MNN and llama.cpp backends
install_deb "cix-mnn_*.deb"
install_deb "cix-llama-cpp_*.deb"

# Install AI engine (postinst installs noe_engine / mnn_engine / cix_engine wheels)
install_deb "cix-ai-engine_*.deb"

# Install AI test suite
install_deb "cix-ai-test_*.deb"

sudo ldconfig

echo ""
if [[ ${#FAILED_PKGS[@]} -eq 0 ]]; then
    echo -e "${GREEN}cix-noe-sdk installed successfully${RESET}"
else
    echo -e "${BOLD_RED}cix-noe-sdk installation completed with errors:${RESET}"
    for p in "${FAILED_PKGS[@]}"; do
        echo -e "  ${BOLD_RED}- ${p}${RESET}"
    done
    echo -e "${YELLOW}Inspect with: dpkg -l | grep cix- ; sudo apt-get install -f${RESET}"
fi

echo ""
echo "Note: host_tools/*.whl are NOE compiler wheels for x86_64."
echo "      Install them manually on your development machine with: pip3 install host_tools/<wheel>"
echo ""

if [[ ${#FAILED_PKGS[@]} -ne 0 ]]; then
    exit 1
fi
