#!/bin/bash

set -euo pipefail

readonly TEAM_ID="8YG68RBKNK"
readonly CERTIFICATE_NAME_ID="XCCMDF9NZ8"
readonly ACTION="${1:-build}"
readonly REPOSITORY_ROOT="$(cd "$(dirname "$0")/.." && pwd)"

# Prefer project-local build tools so the Xcode project does not depend on a
# Homebrew installation or Xcode's restricted build-phase PATH.
export PATH="$REPOSITORY_ROOT/scripts/xcode-tools:$REPOSITORY_ROOT/.tools/bin:$PATH"

find_identity() {
  local policy="$1"
  local kind="$2"

  security find-identity -v -p "$policy" 2>/dev/null |
    awk -v certificate_name_id="("$CERTIFICATE_NAME_ID")" -v kind="$kind" '
      index($0, certificate_name_id) && index($0, kind) && $0 !~ /\(CSSMERR_/ {
        gsub(/^[[:space:]]*[0-9]+\)[[:space:]]*/, "")
        print substr($0, 1, index($0, " ") - 1)
        exit
      }
    '
}

development_identity() {
  local identity

  # Xcode-managed Apple Development certificates are refreshed automatically.
  # Prefer them for this local custom build so an older, revoked Developer ID
  # Application certificate cannot be selected just because it is listed first.
  identity="$(find_identity codesigning "Apple Development")"
  if [[ -z "$identity" ]]; then
    identity="$(find_identity codesigning "Developer ID Application")"
  fi

  printf '%s' "$identity"
}

installer_identity() {
  local identity

  identity="$(find_identity basic "Developer ID Installer")"
  if [[ -z "$identity" ]]; then
    identity="$(find_identity basic "Apple Development")"
  fi

  printf '%s' "$identity"
}

readonly CODE_SIGN_IDENTITY="$(development_identity)"

if [[ -z "$CODE_SIGN_IDENTITY" ]]; then
  cat >&2 <<EOF
error: No valid signing identity was found for Team $TEAM_ID.
Open Xcode > Settings > Accounts, select Team $TEAM_ID, then use
Manage Certificates to create an Apple Development or Developer ID
Application certificate. The certificate must include its private key.
EOF
  exit 1
fi

export PQRS_ORG_CODE_SIGN_IDENTITY="$CODE_SIGN_IDENTITY"

# Karabiner's per-target check-env.sh requires both variables even for a plain
# application build. The installer identity is not used by `make build`, so use
# the application/development identity as a harmless placeholder in that mode.
export PQRS_ORG_INSTALLER_CODE_SIGN_IDENTITY="$CODE_SIGN_IDENTITY"

cd "$REPOSITORY_ROOT"

run_make() {
  # This script runs inside an aggregate Xcode target. Passing that target's
  # build settings (especially its empty PRODUCT_NAME) into the nested
  # xcodebuild processes overrides each Karabiner target and produces an empty
  # Swift module name. Start make with a small, explicit environment instead.
  /usr/bin/env -i \
    HOME="$HOME" \
    USER="${USER:-$(id -un)}" \
    LOGNAME="${LOGNAME:-${USER:-$(id -un)}}" \
    SHELL=/bin/bash \
    TMPDIR="${TMPDIR:-/tmp}" \
    LANG="${LANG:-en_US.UTF-8}" \
    PATH="$PATH" \
    DEVELOPER_DIR="${DEVELOPER_DIR:-}" \
    PQRS_ORG_CODE_SIGN_IDENTITY="$PQRS_ORG_CODE_SIGN_IDENTITY" \
    PQRS_ORG_INSTALLER_CODE_SIGN_IDENTITY="$PQRS_ORG_INSTALLER_CODE_SIGN_IDENTITY" \
    /usr/bin/make "$@"
}

case "$ACTION" in
  build)
    run_make dev-build
    /usr/bin/python3 "$REPOSITORY_ROOT/scripts/prepare-dev-package.py"
    ;;
  *)
    echo "error: Unknown action: $ACTION" >&2
    exit 2
    ;;
esac
