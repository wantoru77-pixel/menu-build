// C++17, libmenu.so, Android ARM64, NDK r26+, -static-libstdc++
#include <jni.h>
#include <android/log.h>
#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <dlfcn.h>
#include <link.h>
#include <cstring>
#include <cmath>
#include <vector>

#define LOG_TAG "libmenu"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

// ==================== ОФФСЕТЫ ИЗ DUMP.CS ====================
namespace Offsets {
    // PlayerController
    constexpr uintptr_t m_PlayerMainCamera = 0xC0; // PlayerMainCamera CEHBGAFBGBCFCAC
    constexpr uintptr_t m_Team = 0x59;             // Team AGACDDDCBFFGEHF
    constexpr uintptr_t m_MaxHealth = 0x12C;       // (предположительно)
    constexpr uintptr_t m_Health = 0x128;          // (предположительно)

    // PlayerMainCamera
    constexpr uintptr_t m_Camera = 0x18;           // Camera HBDEBCBFEEGABFB
    constexpr uintptr_t m_Transform = 0x30;        // Transform CBCBGACGGECGEAA (позиция камеры)

    // Unity Camera (из стандартного UnityEngine)
    constexpr uintptr_t m_WorldToCameraMatrix = 0x60; // Matrix4x4 worldToCameraMatrix
    constexpr uintptr_t m_ProjectionMatrix = 0x9C;    // Matrix4x4 projectionMatrix
}
// =========================================================

// Хелпер для чтения памяти с проверкой
template<typename T>
T Read(uintptr_t addr) {
    if (!addr) return T{};
    return *reinterpret_cast<T*>(addr);
}

// Структура Matrix4x4 (Unity)
struct Matrix4x4 {
    float m[4][4];
};

// W2S (WorldToScreen) через матрицы Unity
bool WorldToScreen(Vector3 world, Matrix4x4 viewMatrix, Matrix4x4 projMatrix, float width, float height, Vector2& out) {
    // Умножение матриц View * Projection
    float viewProj[16];
    // ... стандартное перемножение ...
    
    // Упрощенный вариант через стандартную формулу Unity
    float w = viewProj[3] * world.x + viewProj[7] * world.y + viewProj[11] * world.z + viewProj[15];
    if (w < 0.01f) return false;

    float x = (viewProj[0] * world.x + viewProj[4] * world.y + viewProj[8] * world.z + viewProj[12]) / w;
    float y = (viewProj[1] * world.x + viewProj[5] * world.y + viewProj[9] * world.z + viewProj[13]) / w;

    out.x = (width / 2.0f) + (width / 2.0f) * x;
    out.y = (height / 2.0f) - (height / 2.0f) * y;
    return true;
}

// ==================== ХУКИ ====================
// Оригинальный указатель на eglSwapBuffers
typedef EGLBoolean (*eglSwapBuffers_t)(EGLDisplay, EGLSurface);
eglSwapBuffers_t orig_eglSwapBuffers = nullptr;

EGLBoolean hook_eglSwapBuffers(EGLDisplay dpy, EGLSurface surf) {
    // Вызов рендера меню (ImGui / ESP) перед отрисовкой кадра
    RenderOverlay(); 
    return orig_eglSwapBuffers(dpy, surf);
}

// Функция отрисовки (заглушка для ImGui)
void RenderOverlay() {
    // Здесь будет код ImGui для ESP, если прикрутить его.
}

// ==================== ИНИЦИАЛИЗАЦИЯ ====================
__attribute__((constructor))
void on_load() {
    LOGI("libmenu.so loaded");
    
    // 1. Находим libunity.so и хукаем eglSwapBuffers
    void* handle = dlopen("libunity.so", RTLD_NOW);
    if (handle) {
        void* sym = dlsym(handle, "eglSwapBuffers");
        // Патчинг через inline hook (упрощенно, требует библиотеки для хуков типа Dobby)
    }
    
    // 2. Находим libil2cpp.so, чтобы хукнуть Update игрока
    void* il2cpp = dlopen("libil2cpp.so", RTLD_NOW);
}
