# WinterAtmosphere

A 32-bit ASI plugin project targeting GTA San Andreas 1.0 US / RADMIR CRMP.

## Build

The GitHub Actions workflow builds the Windows x86 Release artifact:

1. Open the **Actions** tab.
2. Select **Build WinterAtmosphere**.
3. Run **Run workflow** (or push a commit).
4. Download the `WinterAtmosphere-ASI` artifact from the completed run.

## Current status

This is the initial build scaffold only. It verifies the x86 ASI build pipeline and DLL entry point.
It does **not** yet implement snow particles, a graphics menu, RenderWare texture/material changes,
ground coverage, fog, or vignette. Those require separate Direct3D 9 / RenderWare integration and
testing in the target game build.

The settings template is `WinterAtmosphere.ini`.
