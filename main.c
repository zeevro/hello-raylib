#include <raylib.h>
#include <raymath.h>

#define X_AXIS ((Vector3){1.0f, 0.0f, 0.0f})
#define Y_AXIS ((Vector3){0.0f, 1.0f, 0.0f})
#define Z_AXIS ((Vector3){0.0f, 0.0f, 1.0f})

#define CAM_OFFSET ((Vector3){0.0f, 10.0f, 10.0f})

#define H_ACCEL (200.0f)
#define MAX_SPEED (20.0f)
#define DRAG_COEF (0.5f)
#define JUMP_SPEED (30.0f)
#define GRAVITY (100.0f)

int main(int argc, char const *argv[]) {
    int windowWidth = 800, windowHeight = 600;

    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);

    InitWindow(windowWidth, windowHeight, "Hello raylib");

    SetTargetFPS(GetMonitorRefreshRate(GetCurrentMonitor()));

    SetExitKey(KEY_Q);

    Vector3 playerPos = {0.0f, 0.5f, 0.0f};
    Vector3 playerHSpeed = {0.0f, 0.0f, 0.0f};
    float playerVSpeed = 0.0f;

    Model myCube = LoadModelFromMesh(GenMeshCube(1.0f, 1.0f, 1.0f));

    Camera camera = {CAM_OFFSET, playerPos, Y_AXIS, 90.0f, CAMERA_PERSPECTIVE};

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_F)) {
            if (!IsWindowFullscreen()) {
                int monitor = GetCurrentMonitor();
                windowWidth = GetScreenWidth();
                windowHeight = GetScreenHeight();
                SetWindowSize(GetMonitorWidth(monitor), GetMonitorHeight(monitor));
                SetWindowState(FLAG_FULLSCREEN_MODE);
            } else {
                SetWindowSize(windowWidth, windowHeight);
                SetWindowState(0);
            }
        }

        float frameTime = GetFrameTime();
        Vector3 accel = {0.0f, 0.0f, 0.0f};

        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
            accel.x += 1.0f;
        if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
            accel.x -= 1.0f;
        if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
            accel.z += 1.0f;
        if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
            accel.z -= 1.0f;

        if (accel.x || accel.z) {
            accel = Vector3Scale(Vector3Normalize(accel), H_ACCEL * frameTime);
            playerHSpeed = Vector3ClampValue(Vector3Add(playerHSpeed, accel), 0.0f, MAX_SPEED);
        } else {
            // playerHSpeed = Vector3Scale(playerHSpeed, 1.0f - DRAG_COEF);
            // playerHSpeed = Vector3Lerp(playerHSpeed, (Vector3){0.0f, 0.0f, 0.0f}, DRAG_COEF);
            playerHSpeed = Vector3MoveTowards(playerHSpeed, (Vector3){0.0f, 0.0f, 0.0f}, H_ACCEL * DRAG_COEF * frameTime);
        }

        if (playerPos.y <= 0.5) {
            playerPos.y = 0.5;
            playerVSpeed = IsKeyPressed(KEY_SPACE) ? JUMP_SPEED : 0.0f;
        } else {
            playerVSpeed -= GRAVITY * frameTime;
        }

        playerPos.x += playerHSpeed.x * frameTime;
        playerPos.z += playerHSpeed.z * frameTime;
        playerPos.y += playerVSpeed * frameTime;

        camera.target = playerPos;
        camera.position = Vector3Lerp(camera.position, Vector3Add((Vector3){camera.target.x, 0.0f, camera.target.z}, CAM_OFFSET), 0.05f);

        BeginDrawing();

        ClearBackground(RAYWHITE);

        BeginMode3D(camera);

        DrawGrid(100, 1.0f);
        myCube.transform = QuaternionToMatrix(QuaternionFromVector3ToVector3(Z_AXIS, Vector3Normalize(playerHSpeed)));
        DrawModel(myCube, playerPos, 1.0f, RED);
        DrawCylinderEx(Vector3Add(playerPos, Vector3Scale(playerHSpeed, 0.1f)), Vector3Add(playerPos, Vector3Scale(playerHSpeed, 0.3f)), 1.0f, 0.0f, 100, BLUE);

        EndMode3D();

        DrawText(TextFormat("Frame: %d x %d\n"
                            "%d FPS\n"
                            "Frame time: %.3f ms\n"
                            "Position: %.3f, %.3f, %.3f\n"
                            "Speed: %.3f, %.3f m/s",
                            GetScreenWidth(), GetScreenHeight(),
                            GetFPS(),
                            frameTime * 1000,
                            playerPos.x, playerPos.z, playerPos.y,
                            Vector3Length(playerHSpeed), playerVSpeed),
                 0, 0, 20, GREEN);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
