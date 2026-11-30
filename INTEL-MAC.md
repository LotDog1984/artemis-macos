# Intel Mac build

This copy is based on [Selene](https://github.com/unjordi/Selene) (a fork of
Artemis Qt, itself a fork of Moonlight Qt), GPL-3.0. The app is still named
Selene.

**Status: these changes have not been compiled or run.**

## Changes

| Area | Problem | Change |
|---|---|---|
| One-time password pairing | Did not verify the host during pairing, and logged the PIN and passphrase | Uses the same verified handshake as PIN pairing |
| Server commands | Success and failure were swapped | Fixed |
| Server commands | Showed made-up commands when the host offered none | Shows only the host's commands |
| Clipboard sync | Did not upload at stream start or on focus | Uploads at both |
| Clipboard sync | The shared clipboard object was deleted with each stream | No longer deleted |
| Quick menu | Mouse mode and fullscreen buttons did nothing | Connected |
| Quick menu | Keyboard capture button did nothing | Removed |

## Build the DMG on GitHub

Every push to `develop` starts a build.

1. Open the [Actions tab](https://github.com/LotDog1984/artemis-macos/actions)
   and wait for **macOS Intel Build**.
2. Open the finished run, download the `selene-macos-intel` artifact and unzip
   it to get the DMG.

## Install on the Mac

The app is not signed. After dragging it to Applications, run this in the Mac's
Terminal:

```bash
xattr -cr /Applications/Selene.app
```

## Test checklist

- [ ] The host appears, or can be added by IP address
- [ ] PIN pairing
- [ ] One-time password pairing (remove the Mac from the host's client list first)
- [ ] Streaming with video, audio, keyboard, mouse and controller
- [ ] Quick menu opens during a stream (Ctrl+Option+Shift+\\) and responds to clicks
- [ ] Clipboard in both directions (enable it in settings and in the host's client permissions)
- [ ] A server command (needs a command configured on the host and the permission)
- [ ] Virtual display option
- [ ] Quit the stream and start a second one
