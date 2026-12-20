# ClickDot

Android Geometry Dash 2.2091 Geode input indicator starter.

## Features
- Bottom-left in-level indicator.
- Displays `HOLD` while Player 1's primary jump input is held, otherwise `CLICK`.
- Yellow default, with blue, red, and white choices.
- Enable/disable setting.
- Uses Geode's normal game input hook, not an Android system overlay.

## Target
- Geometry Dash Android 2.2091
- Geode SDK v6.0.0
- Android64 build
- Package ID: `wyd_j4cob.clickdot`

## Build from a tablet using GitHub Actions
1. Create a new GitHub repository and upload the contents of this project.
2. Keep the `.github/workflows/android.yml` file in that exact path.
3. Push/commit to the `main` branch, or open Actions and manually run **Build ClickDot for Android**.
4. Open the completed workflow run and download the `ClickDot-Android64` artifact.
5. Extract the downloaded artifact ZIP. It should contain a `.geode` package if the build succeeded.

The workflow uses the official `geode-sdk/build-geode-mod` GitHub Action and targets Android64.

## Install
Move the resulting `.geode` file to:

`/storage/emulated/0/Android/media/com.geode.launcher/game/geode/mods/`

Then launch Geometry Dash through the Geode Android launcher and enable ClickDot.

## Notes
This is source code plus a cloud-build workflow, not a precompiled mod. A successful build is not the same as device testing. If the build fails, share the complete GitHub Actions error log so the SDK/API mismatch can be corrected before installing anything.
