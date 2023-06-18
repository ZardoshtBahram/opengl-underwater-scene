# Underwater Scene: OpenGL / C++

A real-time 3D underwater scene rendered with OpenGL and GLSL shaders: a shipwreck, rock arches, plants, a swimming shark, a whale, schools of fish and translucent jellyfish, under a skybox, lit by several lights.

**Stack:** C++ · OpenGL · GLSL · GLFW · GLAD · GLM · Visual Studio 2022

## Screenshots

![View 1: the shipwreck scene](docs/screenshots/shipwreck.png)
<sub>View 1: the shipwreck scene</sub>

<table>
<tr>
<td align="center" width="33%"><img src="docs/screenshots/scene-overview.png" alt="View 2: whole scene from above the water"/><br/><sub>View 2: whole scene from above the water</sub></td>
<td align="center" width="33%"><img src="docs/screenshots/rock-arch.png" alt="View 3: shipwreck through the rock arch"/><br/><sub>View 3: shipwreck through the rock arch</sub></td>
<td align="center" width="33%"><img src="docs/screenshots/shark.png" alt="View 4: shark passing the wreck"/><br/><sub>View 4: shark passing the wreck</sub></td>
</tr>
<tr>
<td align="center" width="33%"><img src="docs/screenshots/jellyfish-transparency.png" alt="View 6: jellyfish with alpha transparency"/><br/><sub>View 6: jellyfish with alpha transparency</sub></td>
<td align="center" width="33%"><img src="docs/screenshots/fish-closeup.png" alt="View 7: fish and plants up close"/><br/><sub>View 7: fish and plants up close</sub></td>
</tr>
</table>


## What's in it
- **Scene composition:** dozens of PLY meshes placed, scaled, rotated and textured in `loadModels.cpp`, with a seafloor and an ocean surface mesh
- **Lighting:** eight configurable lights (`assets/lights.txt`, `cLightManager`) passed as uniform arrays to a per-pixel lighting fragment shader, with debug spheres for placing lights
- **Transparency:** alpha blending for the jellyfish and a semi-transparent ocean surface seen from above and below
- **Texturing:** 2D textures for each model, plus a cube-map skybox
- **Animation:** the shark swims through the scene every frame, and one camera view tracks it
- **Camera:** a free fly camera (WASD/QE) and preset cinematic viewpoints on keys 1–7

## Controls
| Key | View |
|-----|------|
| 1 | Starting view |
| 2 | Whole scene from above the water |
| 3 | Shipwreck from the rock arch |
| 4 | Shark moving past the shipwreck |
| 5 | Whale from the shipwreck |
| 6 | Jellyfish (transparency) |
| 7 | Fish, plants and details up close |
| W A S D Q E | Move the camera |

## Notes
- The rendering framework (shader, VAO and texture managers, fly camera, PLY loading) was provided as a course starter. The scene, model placement, lighting setup, animation, transparency and camera views are my work (`theMain.cpp`, `loadModels.cpp`, `IOHandlers.cpp`, `assets/lights.txt`).
- **The 3D models and textures are not included** (about 185 MB of third-party asset packs whose licences don't allow redistribution). To run the scene, put PLY models in `OpenGLIsDahBest/assets/models/` and BMP textures in `OpenGLIsDahBest/assets/textures/`, using the file names listed in `loadModels.cpp` and `theMain.cpp`.
- Open `BahramZardosht_P2.sln` in Visual Studio 2022 and build x64.
