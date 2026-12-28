#version 300 es

precision highp float;
in vec3 pointColorOut;
out vec4 fragmentColor;

void main() {
    fragmentColor = vec4(pointColorOut, 1.0);
}
