#!/usr/bin/env python3
"""Package the Dev app with the VirtualHID driver pinned by v17.0.0."""

import os
from pathlib import Path
import plistlib
import shutil
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parent.parent
DRIVER = "Karabiner-DriverKit-VirtualHIDDevice"
PKG_ID = "org.pqrs.Karabiner-Elements.Dev"


def run(*args, **kwargs):
    subprocess.run(args, check=True, **kwargs)


def copy_app(target, name, destination):
    source = ROOT / "src/apps" / target / "build/Release" / f"{name}.app"
    run("/usr/bin/ditto", source, destination)


def main():
    output = ROOT / "build"
    output.mkdir(exist_ok=True)
    version = (ROOT / "version").read_text().strip()
    with tempfile.TemporaryDirectory(prefix="dev-pkg-", dir=output) as directory:
        work = Path(directory)
        payload = work / "payload"
        app = payload / "Applications/Karabiner-Elements Dev.app"
        copy_app("SettingsWindow", "Karabiner-Elements", app)

        helpers = app / "Contents/Helpers"
        helpers.mkdir(exist_ok=True)
        for target, name in [
            ("CoreService", "Karabiner-Core-Service"),
            ("ConsoleUserServer", "Karabiner-Console-User-Server"),
            ("ServiceManager-Non-Privileged-Agents", "Karabiner-Elements Non-Privileged Agents v3"),
            ("ServiceManager-Privileged-Daemons", "Karabiner-Elements Privileged Daemons v3"),
        ]:
            copy_app(target, name, helpers / f"{name}.app")

        cli = helpers / "karabiner_cli"
        shutil.copy2(ROOT / "src/bin/cli/build/Release/karabiner_cli", cli)
        resources = app / "Contents/Resources"
        for source in [
            ROOT / "files/complex_modifications_rules_example.json",
            ROOT / "src/apps/localization/build/localizations.json",
            ROOT / "src/scripts/copy_current_profile_to_system_default_profile.applescript",
            ROOT / "src/scripts/remove_system_default_profile.applescript",
            ROOT / "src/scripts/uninstaller.applescript",
            ROOT / "src/scripts/uninstall.sh",
            ROOT / "src/scripts/uninstall_core.sh",
        ]:
            shutil.copy2(source, resources / source.name)

        run("/bin/bash", ROOT / "scripts/codesign.sh", "-i", "org.pqrs.Karabiner-CLI.Dev", cli)
        run("/bin/bash", ROOT / "scripts/codesign.sh", app)
        run("/usr/bin/codesign", "--verify", "--deep", "--strict", app)

        component_plist = work / "components.plist"
        with component_plist.open("wb") as file:
            plistlib.dump([{
                "RootRelativeBundlePath": str(app.relative_to(payload)),
                "BundleIsRelocatable": False,
                "BundleIsVersionChecked": False,
                "BundleHasStrictIdentifier": True,
                "BundleOverwriteAction": "upgrade",
            }], file)
        run(
            "/usr/bin/pkgbuild", "--root", payload,
            "--component-plist", component_plist,
            "--scripts", ROOT / "pkginfo/dev-scripts",
            "--identifier", PKG_ID, "--version", version,
            "--install-location", "/", work / "Installer.pkg",
        )
        dist = (ROOT / "pkginfo/Distribution.xml.in").read_text()
        dist = dist.replace("Karabiner-Elements @VERSION@", f"Karabiner-Elements Dev {version}")
        dist = dist.replace('id="org.pqrs.Karabiner-Elements"', f'id="{PKG_ID}"')
        distribution = work / "Distribution.xml"
        distribution.write_text(dist)
        driver_pkg = ROOT / f"vendor/{DRIVER}/dist/{DRIVER}-8.9.0.pkg"
        shutil.copy2(driver_pkg, work / f"{DRIVER}.pkg")
        package = output / f"Karabiner-Elements-Dev-{version}.pkg"
        run(
            "/usr/bin/productbuild", "--distribution", distribution,
            "--package-path", work, work / package.name,
        )
        os.replace(work / package.name, package)
        print(package)


if __name__ == "__main__":
    main()
