# 3D Volume Renderer Showcase

This is a project I wrote to assist with discussion a few years ago regarding some strategies for displaying volumetric data. It is presented as-is for reference purposes.

## Requirements

 * [Qt](https://www.qt.io) - for windowing and building.
 * [OpenGL](https://www.opengl.org) - used for rendering data.
 * [GLM](https://github.com/icaven/glm) - Mathmatics support for OpenGL projects.
 * [GLEW](https://glew.sourceforge.net) - For locating OpenGL bindings.

## Building

Building this project requires [QMake](https://doc.qt.io/qt-6/qmake-tutorial.html) or [QtCreator](https://www.qt.io/development/tools/qt-creator-ide). For the program to function properly you will need to copy the `shaders` directory and `dummyData.txt` file to the same director as the built `3DVisSampler` executable.
