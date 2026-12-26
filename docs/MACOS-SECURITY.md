# macOS security and the Clonk audio engine

## In short

If macOS blocks `percsynth3~`:

1. Close the warning.
2. Open **System Settings > Privacy & Security** and scroll down to **Security**.
3. Click **Open Anyway** next to `percsynth3~` and confirm.
4. Remove Clonk from the track and add it again. If that is not enough, restart Live.

The button is there for about an hour after the block. If it is gone, load Clonk again so that macOS shows the warning once more.

## Why this happens

Clonk contains its own Max external, `percsynth3~`. An external is a small program that Max loads. macOS checks downloaded programs with Gatekeeper:

- Browsers mark downloads with a quarantine flag (`com.apple.quarantine`).
- For flagged programs, Gatekeeper looks for a signature from a registered Apple developer and for notarization, an automatic malware scan by Apple.
- `percsynth3~` has an ad-hoc signature. It shows that the file is intact, but does not name a developer. The external is not notarized, because that requires a paid Apple developer account.

So the message means that Apple does not know the developer. It does not mean that malware was found. Whether you trust the file is your decision. The next two sections help with it.

## Check your download first

Only make an exception for a file that comes from this repository. Compare its checksum in Terminal:

```sh
shasum -a 256 ~/Downloads/"Clonk 1.0.amxd"
```

The result must match the line in [`SHA256SUMS.txt`](../SHA256SUMS.txt). If it does not, delete the file and download it again.

The complete source of the external is in [`engine/`](../engine). If you would rather not trust a finished binary, [build it yourself](#build-and-sign-it-yourself).

## If "Open Anyway" does not appear

Remove the quarantine flag from this one file, then load the device again:

```sh
xattr -l ~/Downloads/"Clonk 1.0.amxd"
xattr -d com.apple.quarantine ~/Downloads/"Clonk 1.0.amxd"
```

The first command shows the flags. If `com.apple.quarantine` is not listed, the file is not in quarantine and the cause is something else (see the table). Adjust the path if you keep the file elsewhere.

Quit Live before you do this, so that it reads the device again afterwards.

## Find the cause

Open the Max window from Live (right-click the device title bar > **Open Max Window**).

| What you see | Cause | Solution |
|---|---|---|
| "Apple could not verify ..." or "cannot be opened because the developer cannot be verified" | not notarized | Open Anyway, as above |
| "... is damaged and can't be opened" | often the quarantine flag, sometimes a broken download | compare the checksum, then remove the flag |
| `percsynth3~: No such object` | macOS blocked the external, or Live runs as an Intel program | Open Anyway; then check the next row |
| No warning, but no sound on an Apple Silicon Mac | Live is running with Rosetta | quit Live, select it in Finder, choose File > Get Info and turn off "Open using Rosetta" |
| Intel Mac | the external exists for Apple Silicon only | not supported |
| No button on a work or school Mac | the administrator blocks exceptions | ask the administrator |

## What you should not do

- **Do not turn Gatekeeper off** for the whole system (`spctl --master-disable` or `--global-disable`). Clonk does not need it.
- **Do not turn off System Integrity Protection.** Clonk does not need that either.
- **Do not clear flags for whole folders** such as Downloads or Applications. This also removes the check from other files.

## Build and sign it yourself

You need an Apple Silicon Mac, the Xcode Command Line Tools and the [Max SDK base](https://github.com/Cycling74/max-sdk-base).

```sh
cd engine
./build_mac.command /path/to/max-sdk-base
```

The script builds `externals/percsynth3~.mxo` and signs it ad hoc on your Mac. Check the result:

```sh
codesign --verify --verbose=2 "externals/percsynth3~.mxo"
lipo -archs "externals/percsynth3~.mxo/Contents/MacOS/percsynth3~"
```

`lipo` must print `arm64`. To use your build in the device, see [Building](BUILDING.md#put-a-new-external-into-the-device).

### For developers with an Apple Developer ID

A Developer ID signature and notarization avoid the warning for your users. Sign and notarize the external before you freeze it into the device:

```sh
codesign --force --timestamp --options runtime \
  --sign "Developer ID Application: YOUR NAME (TEAMID)" "externals/percsynth3~.mxo"
ditto -c -k --keepParent "externals/percsynth3~.mxo" percsynth3.zip
xcrun notarytool submit percsynth3.zip --keychain-profile YOUR_PROFILE --wait
```

Test the result in Live on a second Mac. This route has not been used for Clonk 1.0.

If you change anything inside the `.mxo` after signing, the signature becomes invalid and Apple Silicon refuses to load it. Sign again after every change.

## Sources

- Apple: [Open apps safely on your Mac](https://support.apple.com/en-us/102445)
- Apple: [Open a Mac app from an unknown developer](https://support.apple.com/guide/mac-help/mh40616/mac)
- Apple: [Notarizing macOS software before distribution](https://developer.apple.com/documentation/security/notarizing-macos-software-before-distribution)
