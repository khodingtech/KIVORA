# Kivora Studio 0.1.3 · Offline licensing edition

Windows x64 release. No subscription, remote account, server or paid API. The existing Options licence text is for legal terms. The new Licences screen controls access.

## Publisher

1. Select a release EXE. Set the exact product and publisher names, for example Zenith Studio and Khoding Technologies. The same Windows profile must issue future cards. The first licensed build or issuance creates a per-product ECDSA P-256 key in the current user's Microsoft Software Key Storage Provider. Only the public key travels with the app. A different computer or account can issue cards for its own build, but those cards will not verify against yours. Maintain a secure full system backup and test recovery before relying on this for sales. There is no key migration utility or recovery service. Anyone with access to the signing account can issue.
2. Click Licences and enable Licensed product. Select the duration by clicking the term button. The cycle is 7 days, 14 days, 3 calendar months, perpetual, 30 days, 6 calendar months and 12 calendar months. Month end clamps to the last day of the target month. Time starts when issued in UTC. A free trial is an issued card, not an automatic one-time trial.
3. Enter a customer name or order reference. Issue licence creates a fresh 25-character serial and a signed HTML document. Save it outside your source folder using the .kivora.html ending. Keep a private copy. Load existing card checks a prior licence. Changing the product or publisher requires a matching new licence. Keep the publisher and product names identical across compatible versions. Version numbers do not restrict the licence.
4. Recommended for reuse: leave Include this card OFF, build once and distribute the same installer. Give each customer only their own original HTML file. Never publish the card. The customer needs the signed document as well as the serial. A screenshot or printout alone cannot activate.
5. For a personalised installer tick Include this card and build a fresh EXE outside the release folder. This embeds the selected card. Give this installer to that customer only. The original HTML is reconstructed in Documents on first launch. Anyone with this installer can obtain the serial. Do not put any licence cards in a public build. Include this card resets when reopening a project. The project stores licensing=1 and duration=0..6 but never the selected card or signing key.
6. Prefer a Start menu or desktop shortcut. Both point to KivoraAccess.exe for licensed builds. The setup itself installs fully without an activation prompt. Unlicensed products continue to open directly. KivoraAccess.exe and KivoraRemove.exe are reserved names.

## Customer

Open the installed shortcut after setup. If you received a separate .kivora.html file, choose Import card. If the installer includes the card, click Open folder. View the trusted original in your browser and paste the five groups into the serial field. Click Activate and open. Dashes, spaces and case are optional. A verified card is regenerated under your Windows Documents folder in the product's directory as Product.kivora.html. A renewal replaces that copy. Save the original privately. Sample.html is intentionally invalid.

The launcher checks the signed activation on each start. A renewal reminder appears during the final 72 hours when using the launcher. Expired cards cannot open the product through the launcher. Open KivoraAccess.exe --renew to import a replacement early. A renewal does not require reinstallation. Activation is per Windows user under LocalAppData and is retained on uninstall. There is no background notification service.

## Application integration

For mandatory protection integrate the check into the product before packaging it. Calling the installed main EXE directly otherwise bypasses the shortcut. Do not sell a shortcut-only build as protected. C++17 startup example with KivoraLicence.hpp:

    if (!kivora::active()) {
        MessageBoxW(nullptr, L"Open the installed shortcut to activate.", L"Licence required", MB_OK);
        return 1;
    }

For a bundled Python EXE call kivora_check.active() from the supplied module. Other platforms can execute the absolute path to KivoraAccess.exe beside the product with the single argument --check. Exit 0 means valid. Treat every other result, timeout or missing helper as inactive. The helper never launches a second copy in check mode. Run on startup and before paid actions, and periodically during long sessions for expiry while open. Save user work before locking paid actions. No patching or automatic modification of existing EXEs.

## Offline limits

Cards are transferable. This edition has no central seat count, device binding, remote revocation or trusted time server. The launcher stores a last-seen UTC timestamp and rejects substantial backward clock changes. An administrator can alter local files, the helper or the clock. It cannot guarantee enforcement against that. The serial and customer name are visible on the card. Use non-sensitive references. Only open HTML from a trusted source. Signature checks cover the embedded claims. The displayed text of a third-party edited HTML file is not authoritative. The launcher regenerates a clean document from verified data.

## Validation

Local host tests use OpenSSL adapters to exercise the C licensing routines. Windows uses NCrypt and BCrypt. A live Windows test of key storage, initial activation, expiration, renewal, installer shortcuts and the integrated product is still required before customer distribution.
