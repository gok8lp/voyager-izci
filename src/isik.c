#include "isik.h"

/* Işık yönü: gezegen merkezinden orijine. Normal matNormal ile dünya uzayına taşınır. */
#if defined(PLATFORM_WEB)
static const char *kose_kaynak =
    "#version 100\n"
    "attribute vec3 vertexPosition;\n"
    "attribute vec2 vertexTexCoord;\n"
    "attribute vec3 vertexNormal;\n"
    "uniform mat4 mvp;\n"
    "uniform mat4 matModel;\n"
    "uniform mat4 matNormal;\n"
    "varying vec2 uv;\n"
    "varying vec3 nrm;\n"
    "varying vec3 isikYonu;\n"
    "void main() {\n"
    "  uv = vertexTexCoord;\n"
    "  nrm = normalize((matNormal*vec4(vertexNormal, 0.0)).xyz);\n"
    "  isikYonu = normalize(-(matModel*vec4(0.0, 0.0, 0.0, 1.0)).xyz);\n"
    "  gl_Position = mvp*vec4(vertexPosition, 1.0);\n"
    "}\n";

static const char *parca_kaynak =
    "#version 100\n"
    "precision mediump float;\n"
    "varying vec2 uv;\n"
    "varying vec3 nrm;\n"
    "varying vec3 isikYonu;\n"
    "uniform sampler2D texture0;\n"
    "uniform vec4 colDiffuse;\n"
    "void main() {\n"
    "  vec4 t = texture2D(texture0, uv)*colDiffuse;\n"
    "  float d = max(dot(normalize(nrm), normalize(isikYonu)), 0.0);\n"
    "  gl_FragColor = vec4(t.rgb*(0.08 + 0.92*d), t.a);\n"
    "}\n";
#else
static const char *kose_kaynak =
    "#version 330\n"
    "in vec3 vertexPosition;\n"
    "in vec2 vertexTexCoord;\n"
    "in vec3 vertexNormal;\n"
    "uniform mat4 mvp;\n"
    "uniform mat4 matModel;\n"
    "uniform mat4 matNormal;\n"
    "out vec2 uv;\n"
    "out vec3 nrm;\n"
    "out vec3 isikYonu;\n"
    "void main() {\n"
    "  uv = vertexTexCoord;\n"
    "  nrm = normalize((matNormal*vec4(vertexNormal, 0.0)).xyz);\n"
    "  isikYonu = normalize(-(matModel*vec4(0.0, 0.0, 0.0, 1.0)).xyz);\n"
    "  gl_Position = mvp*vec4(vertexPosition, 1.0);\n"
    "}\n";

static const char *parca_kaynak =
    "#version 330\n"
    "in vec2 uv;\n"
    "in vec3 nrm;\n"
    "in vec3 isikYonu;\n"
    "uniform sampler2D texture0;\n"
    "uniform vec4 colDiffuse;\n"
    "out vec4 finalColor;\n"
    "void main() {\n"
    "  vec4 t = texture(texture0, uv)*colDiffuse;\n"
    "  float d = max(dot(normalize(nrm), normalize(isikYonu)), 0.0);\n"
    "  finalColor = vec4(t.rgb*(0.08 + 0.92*d), t.a);\n"
    "}\n";
#endif

Shader isik_yukle(void) { return LoadShaderFromMemory(kose_kaynak, parca_kaynak); }
