<p align="center"><img src="logo.png" width="156" alt="Kivora retro folder"></p>
<h1 align="center">Kivora</h1>
<p align="center"><strong>One release folder. One Windows installer.</strong><br>Khoding Technologies · South Africa</p>
<p align="center"><img src="https://img.shields.io/badge/Windows-x64-BAA1EF"> <img src="https://img.shields.io/badge/native-C-62D8CE"> <img src="https://img.shields.io/badge/0.1.1-preview-251E32"></p>

Kivora turns a self-contained Windows app folder into an offline setup EXE. The builder carries its own native setup wizard. No runtime download, cloud service or subscription is required.

[![Build and check](https://github.com/khodingtech/Kivora/actions/workflows/build.yml/badge.svg)](https://github.com/khodingtech/Kivora/actions/workflows/build.yml)

## Retro desktop · v0.1.1

![Builder and setup layout rendered from retro.h with sample data](preview.svg)

The lavender builder packages an app. Teal setup installs it. Pink marks removal. Use **Change** to switch folders before building. Tab cycles controls, Enter activates the focused action and Esc closes an idle window. Drag the coloured title bar to move the window. The moving blocks indicate activity only. Green signals success and pink signals a problem.

This illustration uses the shared drawing code and sample data. Native fonts and controls may vary. The Windows file picker and confirmation dialogs keep their system appearance.

## Version history

These are retrospective project dates. Both downloads are unsigned Windows x64 previews. Each ZIP includes the portable builder, optional installer and executable checksums.

- **V0.1.0 (25/12/25)** — Native Windows builder and offline installer. [Download ZIP](https://github.com/khodingtech/Kivora/raw/refs/heads/main/downloads/Kivora-v0.1.0.zip) · [SHA-256](downloads/Kivora-v0.1.0.zip.sha256)
- **V0.1.1 (30/12/25)** — Retro desktop interface and new folder icon. [Download ZIP](https://github.com/khodingtech/Kivora/raw/refs/heads/main/downloads/Kivora-v0.1.1.zip) · [SHA-256](downloads/Kivora-v0.1.1.zip.sha256)

[GitHub releases](https://github.com/khodingtech/Kivora/releases)

## Get the preview

Open [Build and check](https://github.com/khodingtech/Kivora/actions/workflows/build.yml), choose a successful main run, and download **Kivora-x64** under Artifacts while signed in. This is a preview. Windows packaging checks do not test interactive installation or removal.

## Build your first setup

1. Extract the zip. Run **Kivora.exe** directly. **Kivora-Setup.exe** is optional and installs the builder itself for all users.
2. Put your app and its dependencies in a clean release folder such as C:\Build\Zenith. Remove secrets, source files and unrelated data. Everything inside, including hidden files, will be packaged.
3. Click **Select EXE** and choose the main program at the top of that folder. Edit the application name and version, then click **Build installer**.
4. Find **C:\Build\Zenith-Setup.exe** beside the folder. Existing outputs are never replaced. Test it in a disposable Windows environment before distribution.

### PowerShell

    Start-Process .\Kivora.exe -ArgumentList '"C:\Build\Zenith\Zenith.exe" "Zenith Studio" 1.0.0' -Wait -PassThru

Exit code 0 means success in CLI mode. Use an absolute local drive path. The three arguments are required together. The folder name controls the output filename.

## What setup changes

The wizard requests administrator access and installs into a new folder under Program Files. It creates common Desktop and Start menu shortcuts and registers an uninstaller under HKLM. Open Windows Settings → Apps → Installed apps to remove the app. Close it first. Files added under new names are retained. Files matching installed names are removed even if edited. Restart to finish deleting the running uninstaller. Remove a previous installation and restart before reinstalling.

## Preview limits

Unsigned experimental binaries. Only use trusted inputs. Checksums detect accidental corruption and do not authenticate a publisher. Test in a VM. The Windows smoke test covers packaging only. Verify elevation, shortcut launch, removal and reboot manually. No upgrade engine, signing support, script configuration, custom registry actions or destination picker yet. Keep paths under 258 characters, use fewer than 32 nested folders and at most 10,000 entries. Output must be below 4 GiB. Avoid links, reserved Windows names, and the filename KivoraRemove.exe. The animated line indicates activity, not percent complete.

## Engineering

Run **bash check.sh** and **python3 sample.py** from x86-64 Linux with GCC 12–14, GNU binutils with i386pep and Python 3. Build.py generates import libraries from system API names, links Windows GUI binaries and writes icon and UAC resources. The builder embeds the admin stub. Native Windows LZMS compression operates in 1 MiB blocks with a stored fallback. Each file or directory has a fixed UTF-16 record. A footer holds app metadata, record count, checksum, stub length and mode. The sample uses stored blocks. Run **smoke.ps1** on Windows x64 after building.

## Identity

The Kivora folder pairs a bold K with a download arrow. The desktop palette uses plum ink #251E32, cream #FFF2CE, gold #FFCF57, lavender #BAA1EF and aqua #62D8CE. Use [Kivora.ico](Kivora.ico) for Windows shortcuts. The builder, generated installers and removal wizard share the same icon resource.

Topics: windows, installer, win32, packaging, c, setup, lzms, khoding-technologies
