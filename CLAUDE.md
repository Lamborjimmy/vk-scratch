# vk-scratch

A learning project. The user finished https://vkguide.dev (that code is in `../vk-journey`),
understands the graphics pipeline in general, and wants to become confident writing Vulkan
from scratch. The old engine felt overwhelming because everything was there at once, so this
project starts empty and adds one idea at a time.

## How we work
- The user writes all the Vulkan code. Do not write or edit `main.cpp` unless asked.
  Build setup (CMake and similar) is fine for Claude to do.
- Before a step: give the goal, the concepts and what "done" looks like, without code.
- When the user is stuck: a question first, then a hint, then the relevant docs. Show code only if asked.
- After a step: review the code and ask the user to explain the key parts back.
- Only discuss the current step. Keep tasks small.

## Rules for the code
- One `main.cpp`, no classes or engine structure for now.
- Only SDL2, GLM and the Vulkan SDK. No vk-bootstrap and no copied `vkinit` helpers.
  VMA may come in once memory has been allocated by hand.
- Validation layers always on.
- References: the Vulkan spec and docs, not vkguide or `../vk-journey`.

## Steps
1. Window and `VkInstance` with validation on. Done: opens and closes with no errors.
2. Pick a GPU, create the device and queue. Done: prints the GPU's name.
3. Surface and swapchain. Done: prints the number of swapchain images.
4. Command buffer and synchronization. Done: the window is one solid colour.
   This is the hardest step, so split it up.
5. Shaders and pipeline. Done: a triangle.
6. Vertex and index buffers, matrices, depth. Done: a cube.

After that: texture, window resizing, clean shutdown. Later features: lighting, shadow mapping,
HDR and bloom, GPU particles, GPU culling.

**Current step: moving the Vulkan objects into a struct with init and cleanup functions, then step 3. Steps 1 and 2 are done.** Update this line when a step is finished.

Open question for the user in step 1: what is a `VkInstance` for, and why does Vulkan need one
before it can talk to the GPU?

## Debugging routine
Run after every small change. Read only the first validation error, find the `vk...` call it
names, then say what Vulkan expected and what it was given.
