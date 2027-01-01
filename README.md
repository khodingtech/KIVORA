<p align="center">
  <img src="logo.png" width="144" alt="Kivora retro folder logo">
</p>

<h1 align="center">KIVORA</h1>

<p align="center">
  <strong>One release folder. One Windows installer.</strong><br>
  Khoding Technologies · South Africa
</p>

<p align="center">
  <a href="https://github.com/khodingtech/KIVORA/releases/tag/v0.1.3"><img src="https://img.shields.io/badge/Version-0.1.3-8c6adb?style=flat-square" alt="Version: 0.1.3"></a>
  <a href="#start-here"><img src="https://img.shields.io/badge/Windows-x64-baa1ef?style=flat-square" alt="Windows: x64"></a>
  <a href="#verification"><img src="https://img.shields.io/badge/Native-C-62d8ce?style=flat-square" alt="Native: C"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-MIT-2ea44f?style=flat-square" alt="License: MIT"></a>
</p>

<p align="center">
  <a href="https://github.com/khodingtech/KIVORA/actions/workflows/build.yml"><img src="https://github.com/khodingtech/KIVORA/actions/workflows/build.yml/badge.svg?branch=main" alt="Build and check"></a>
</p>

<p align="center">
  <a href="https://github.com/khodingtech/KIVORA/releases/tag/v0.1.3"><strong>Download</strong></a> ·
  <a href="#start-here">Start here</a> ·
  <a href="LICENSING.md">Licensing guide</a> ·
  <a href="#verification">Verification</a> ·
  <a href="LICENSE">MIT license</a>
</p>

Kivora turns a self-contained Windows app folder into an offline setup EXE. The builder carries its own native setup wizard. No runtime download, cloud service or subscription is required.


## Studio 0.1.3 · Offline licensing

[Download for Windows x64](https://github.com/khodingtech/KIVORA/releases/download/v0.1.3/Kivora-v0.1.3-x64.zip) · [Release notes](https://github.com/khodingtech/KIVORA/releases/tag/v0.1.3) · [MIT licence](LICENSE)

Issue signed serials for trials, fixed terms or lifetime access. The launcher checks activation offline. Integrate the application check to cover direct EXE launches. [Read the licensing guide](LICENSING.md).

![Studio licence editor layout preview with sample data](preview.svg)

## Start here

Extract the ZIP. Open **Kivora.exe** directly to run Studio without installing it. **Kivora-Setup.exe** is optional. It installs the same builder for all users under Program Files and requires administrator access. This unsigned development build has not been executed on a Windows desktop here. Use an isolated Windows test machine before distributing anything. Do not disable Windows protections.

1. Put the app and everything it needs in its own local folder, for example C:\Build\Zenith. Keep secrets, personal files and prior installers outside. Hidden files are included.
2. Choose EXE or drop the primary executable on the studio. Set the name, version, publisher and output. Use a fresh filename outside the source directory. Existing files are protected.
3. On Files, list excluded names or suffix patterns separated by semicolons, such as .git;.env;*.pdb. Rescan to inspect the included paths. A top-level folder named Extras becomes optional for the recipient.
4. On Designer, choose a colour preset and enter a short welcome. Load a 128 × 128 PNG of at most 65,536 bytes to replace the generated application's setup icon. Use Reset app logo to return to the Kivora icon. The credit switch only changes the footer.
5. Under Options select the app folder name within Program Files, default shortcuts and compression. Paste up to 2,047 UTF-16 units of licence terms to require explicit acceptance. Empty terms skip this screen.
6. Select Preview to inspect the wizard without installing. Exit preview returns to Designer. Preview selections do not change the project.
7. Save project and select Build installer. Inspect the package confirmation. A successful build shows the path. Verify the file before sharing it.

## Projects and command line

Both .kiv and .kvs use UTF-8 key=value data. Start from Example.kvs, setting source first after KIVORA=13. Use absolute local Windows paths. Unknown keys fail validation. These files cannot execute arbitrary scripts. In terms, \n encodes a line break and \\ encodes a backslash.

Themes 0–6 are Classic, Retro, Modern, Fluent, Arcade, Corporate and Custom. They change colours on a shared layout. Custom accent accepts a decimal RGB value. Compression 5 uses Windows LZMS, 4 uses XPRESS Huffman and 0 stores data. Compressed blocks fall back to Store if they would grow.

    Kivora.exe "C:\Projects\Zenith.kiv"
    Kivora.exe /build "C:\Projects\Zenith.kvs"
    Kivora.exe "C:\Build\Zenith\Zenith.exe" "Zenith Studio" 1.0.0
    Kivora.exe /verify "C:\Build\Zenith-Setup.exe"

For automation wait for the GUI process to finish. Exit code 0 means success and 1 means failure. Verification reads all records and checks their SHA-256 values without installing. Hashes detect corruption, but cannot authenticate the publisher. Generated setup accepts /silent only when no terms need acceptance. UAC still applies.

Save As duplicates a project. The previous save is copied to .bak. Rename a copy to .kiv to open it. Recent opens the last saved project. Recover opens the last autosaved working copy. Autosave runs every 30 seconds in the workspace and before preview and build. %LOCALAPPDATA%\KivoraStudio holds recovery.kiv, recent.txt and history.txt. They may contain local paths. The log viewer reads short logs, and longer logs can be opened in a text editor.

## Maintenance and limits

Reopen the same installer to restore missing files to an intact matching installation. Close the app before removal through Installed apps. Files with changed contents and new files are preserved. The running uninstaller is scheduled for deletion after restart. A retained folder or existing installation blocks replacement. Preserve any personal data and choose a clean location for a new version. Do not use this to upgrade another installation in place.

The package is one local source tree, up to 10,000 entries, under 32 levels, with ordinary Windows paths under 258 characters. Links and junctions are unsupported. The app executable name is limited to 63 characters. Reserve KivoraRemove.exe for the uninstaller. Total output must be smaller than 4 GiB. Install location is a single folder in Program Files. The 0.1.3 format is independent of legacy setup files. Use an older version's own uninstaller for old installations.

Pause and cancel apply during transfer. Cancellation and handled failures attempt cleanup of newly created files. Power-loss recovery, in-place upgrades, Authenticode signing, translations, custom wizard page ordering, multiple source roots, automatic dependency discovery, Zstandard and LZMA2 are not included. Presets share a layout. No SALT, paid services or network are required.

## Verification

Local checks use Windows x64 cross-compilation and Linux host tests with file and API adapters. The test package uses Store. Windows-Check.ps1 is an optional non-installing check for Windows. It tests all three modes, verification and overwrite refusal. A successful packaging test does not verify UAC, the graphical wizard, shortcut creation, registry entries or reboot cleanup.

To rebuild from the source archive on x86-64 Debian 13 install GCC 14, GNU binutils with i386pep support, libc6-dev, libssl-dev and Python 3. Run bash check.sh. OpenSSL is used by the Linux test harness only. Windows uses CNG. Run bash render.sh with Inkscape to regenerate the layout illustration. Run tests only in a fresh, dedicated workspace. No Git remote, publishing scripts or release workflows are required.

<!-- KHODING-CORPORATE-FOOTER:BEGIN -->
---

<p align="center">
  <a href="https://github.com/khodingtech"><img src="docs/brand/khoding-technologies.webp" width="320" alt="Khoding Technologies official corporate logo"></a>
</p>

<p align="center">
  <strong>Khoding Technologies</strong><br>
  South Africa
</p>

<p align="center">
  <strong>Contact &amp; enquiries</strong><br>
  <a href="mailto:khodingtechnologies@outlook.com">khodingtechnologies@outlook.com</a><br>
  <a href="tel:+27680813261">Call +27 68 081 3261</a> · <a href="https://wa.me/27680813261">WhatsApp</a><br>
  <a href="https://github.com/khodingtech">@khodingtech on GitHub</a><br>
  <a href="https://github.com/khodingtech?tab=repositories">Product portfolio</a> · <a href="LICENSE">MIT License</a>
</p>

<p align="center"><sub>Corporate identity: Khoding Technologies. The project is governed by its linked license; third-party materials retain their respective terms.</sub></p>
<!-- KHODING-CORPORATE-FOOTER:END -->
