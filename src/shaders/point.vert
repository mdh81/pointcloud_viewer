#version 300 es

precision highp float;

in vec3 modelCoordinates;
in vec3 pointColorIn;
out vec3 pointColorOut; 
uniform mat4 modelViewTransform;
uniform float pointSize;

void main() {
    pointColorOut = pointColorIn;
    gl_Position = modelViewTransform * vec4(modelCoordinates, 1.0);
    gl_PointSize = pointSize;
}
