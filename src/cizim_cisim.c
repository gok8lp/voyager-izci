#include "cizim_cisim.h"
#include "doku.h"
#include "gezegen.h"
#include "isik.h"
#include "raymath.h"
#include "rlgl.h"
#include <math.h>

#define HALKA_PARCA 64
#define HALKA_IC 1.3f
#define HALKA_DIS 2.3f

static Shader isik;
static Model kure[GEZEGEN_SAYISI], halka;
static Texture2D kure_doku[GEZEGEN_SAYISI], halka_doku, gunes_doku, korona_doku;
static int hazir;

/* Eksen eğimi, derece (Satürn 27, gerçek: Dünya 23.4, Mars 25). */
static const float egim[GEZEGEN_SAYISI] = {0, 0, 23.4f, 25.0f, 3.0f, 27.0f, 0, 0};

static Mesh halka_mesh(void)
{
    Mesh m = {0};
    int n = HALKA_PARCA;
    m.vertexCount = 2 * (n + 1);
    m.triangleCount = 2 * n;
    m.vertices = MemAlloc((unsigned)m.vertexCount * 3 * sizeof(float));
    m.normals = MemAlloc((unsigned)m.vertexCount * 3 * sizeof(float));
    m.texcoords = MemAlloc((unsigned)m.vertexCount * 2 * sizeof(float));
    m.indices = MemAlloc((unsigned)m.triangleCount * 3 * sizeof(unsigned short));
    for (int i = 0; i <= n; i++) {
        float a = 2.0f * PI * (float)i / (float)n, c = cosf(a), s = sinf(a);
        for (int k = 0; k < 2; k++) {  /* 0: iç kenar, 1: dış kenar */
            int v = 2 * i + k;
            float r = k ? HALKA_DIS : HALKA_IC;
            m.vertices[v * 3] = r * c;
            m.vertices[v * 3 + 1] = 0.0f;
            m.vertices[v * 3 + 2] = r * s;
            m.normals[v * 3 + 1] = 1.0f;
            m.texcoords[v * 2] = (r - HALKA_IC) / (HALKA_DIS - HALKA_IC);
            m.texcoords[v * 2 + 1] = 0.5f;
        }
    }
    for (int i = 0; i < n; i++) {
        unsigned short a = (unsigned short)(2 * i), *t = m.indices + 6 * i;
        t[0] = a; t[1] = a + 1; t[2] = a + 2;
        t[3] = a + 1; t[4] = a + 3; t[5] = a + 2;
    }
    UploadMesh(&m, false);
    return m;
}

static void model_hazirla(Model *m, Texture2D t, Shader s, float egim_derece)
{
    m->materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = t;
    if (s.id) m->materials[0].shader = s;
    m->transform = MatrixRotateZ(egim_derece * DEG2RAD);
}

void cisim_baslat(void)
{
    if (hazir) return;
    isik = isik_yukle();
    for (int g = 0; g < GEZEGEN_SAYISI; g++) {
        kure_doku[g] = doku_gezegen(g);
        kure[g] = LoadModelFromMesh(GenMeshSphere(1.0f, 32, 32));
        model_hazirla(&kure[g], kure_doku[g], isik, egim[g]);
    }
    halka_doku = doku_halka();
    halka = LoadModelFromMesh(halka_mesh());
    model_hazirla(&halka, halka_doku, (Shader){0}, egim[SATURN]);
    gunes_doku = doku_gunes();
    korona_doku = doku_korona();
    hazir = 1;
}

/* UnloadModel paylaşılan shader/dokuyu da boşaltabilir; çift boşaltmayı önlemek için varsayılana çevirilir. */
static void modeli_birak(Model m)
{
    m.materials[0].shader.id = rlGetShaderIdDefault();
    m.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture.id = rlGetTextureIdDefault();
    UnloadModel(m);
}

void cisim_kapat(void)
{
    if (!hazir) return;
    for (int g = 0; g < GEZEGEN_SAYISI; g++) {
        modeli_birak(kure[g]);
        UnloadTexture(kure_doku[g]);
    }
    modeli_birak(halka);
    UnloadTexture(halka_doku);
    UnloadTexture(gunes_doku);
    UnloadTexture(korona_doku);
    UnloadShader(isik);
    hazir = 0;
}

void gunes_ciz(float yaricap, Camera3D kamera)
{
    Vector3 orijin = {0, 0, 0};
    if (!hazir) return;
    rlDisableDepthMask();  /* korona derinliğe yazmaz: arkasındaki çizgileri silmesin */
    DrawBillboard(kamera, korona_doku, orijin, yaricap * 6.0f, WHITE);
    rlEnableDepthMask();
    DrawBillboard(kamera, gunes_doku, orijin, yaricap * 2.0f, WHITE);
}

static void halka_ciz(Vector3 konum, float r)
{
    rlDisableBackfaceCulling();
    rlDisableDepthMask();
    DrawModelEx(halka, konum, (Vector3){0, 1, 0}, 0.0f, (Vector3){r, r, r}, Fade(WHITE, 0.9f));
    rlEnableDepthMask();
    rlEnableBackfaceCulling();
}

void gezegen_ciz(int gezegen, Vector3 konum, float yaricap, float donus_derece)
{
    if (!hazir || gezegen < 0 || gezegen >= GEZEGEN_SAYISI) return;
    /* kutup ekseni = eğimli y; dönüş bu eksen etrafında */
    Vector3 eksen = Vector3Transform((Vector3){0, 1, 0}, kure[gezegen].transform);
    DrawModelEx(kure[gezegen], konum, eksen, donus_derece, (Vector3){yaricap, yaricap, yaricap}, WHITE);
    if (gezegen == SATURN) halka_ciz(konum, yaricap);
}
