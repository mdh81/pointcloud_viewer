#version 300 es

precision highp float;

in vec4 positionAndColor;
out vec3 pointColorOut; 
uniform mat4 modelView;
uniform mat4 projection;
uniform float pointSize;

void main() {
    int clrInt = floatBitsToInt(positionAndColor.w);
    pointColorOut = vec3((clrInt >> 16) & 0xFF, (clrInt >> 8) & 0xFF, clrInt & 0xFF);
    pointColorOut /= 255.F;
    gl_Position = projection * modelView * vec4(positionAndColor.xyz, 1.0);
    gl_PointSize = pointSize;
}
