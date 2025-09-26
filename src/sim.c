#include "sim.h"
#include "socket.c"


#define SCREEN_WIDTH 2000
#define SCREEN_HEIGHT 2000
#define ROBOT_SIZE 20.0
#define TARGET_FPS 500


// void
// draw_absolute_grid(Camera2D camera, float gridStep)
// {
//     Vector2 zero = { 0, 0 };
//     Vector2 topLeft = GetScreenToWorld2D(zero, camera);
//     Vector2 screen = { SCREEN_WIDTH, SCREEN_HEIGHT };
//     Vector2 bottomRight = GetScreenToWorld2D(screen, camera);
//
//     for (float x = floorf(topLeft.x / gridStep) * gridStep; x < bottomRight.x; x += gridStep) {
//         Vector2 start = { x, topLeft.y };
//         Vector2 end = { x, bottomRight.y };
//         DrawLineV(start, end, (x == 0) ? RED : LIGHTGRAY);
//     }
//
//     for (float y = floorf(topLeft.y / gridStep) * gridStep; y < bottomRight.y; y += gridStep) {
//         Vector2 start = { topLeft.x, y };
//         Vector2 end = { bottomRight.x, y };
//         DrawLineV(start, end, (y == 0) ? RED : LIGHTGRAY);
//     }
// }

void
draw_log_line(int line, const char *format, ...)
{
    char buffer[512];
    va_list args;

    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    DrawText(buffer, 10, 10 + line * 30, 20, BLACK);
}

void save_position_to_file() {
    // std::string filename = "new_positions.json";
    // std::ifstream input_file(filename);
    // json j;
    //
    // int id = 0;
    //
    // if (input_file.is_open()) {
    //     input_file >> j;
    //     input_file.close();
    // } else {
    //     // If the file doesn't exist or is empty, start with an empty array
    //     j = json::object();
    // }
    // if (!j.contains("points") || !j["points"].is_array()) {
    //     j["points"] = json::array();
    // }
    //
    // if (!j["points"].empty() && j["points"].back().contains("id")) {
    //     id = j["points"].back()["id"];
    //     id += 1; // increment for new entry
    // }
    //
    // auto nav = robot.ublox.get_latest<Nav_Pvat>(Msg_Type::NAV_PVAT);
    // if (nav.has_value()) {
    //     Nav_Pvat nav_pvat = nav.value();
    //     Ecef ecef = cppmap3d::geodetic2ecef(nav_pvat.llh);
    //     json new_entry = {
    //         {      "id",                           id },
    //         {       "x",                     ecef.x() },
    //         {       "y",                     ecef.y() },
    //         {       "z",                     ecef.z() },
    //         {     "lat", nav_pvat.llh.lat() * RAD2DEG },
    //         {     "lon", nav_pvat.llh.lon() * RAD2DEG },
    //         {     "alt",           nav_pvat.llh.alt() },
    //         { "bearing",         nav_pvat.veh_heading },
    //     };
    //     j["points"].push_back(new_entry);
    //     ecef.x() /= 1000;
    //     ecef.y() /= 1000;
    //     ecef.z() /= 1000;
    // std::cout << "pushed new Ecef_Point: " << ecef.raw().transpose() << std::endl;
    // }
    //
    // std::ofstream output_file(filename);
    // if (output_file.is_open()) {
    //     output_file << j.dump(4); // Pretty print with 4-space indentation
    //     output_file.close();
    // } else {
    // std::cerr << "Failed to open file for writing\n";
    // }
}




int
main(void)
{
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "3D Box with Ground Grid");
    SetTargetFPS(TARGET_FPS);

    // Define the camera to look into our 3D world
    Camera3D camera = { 0 };
    camera.position = (Vector3){ 10.0f, 10.0f, 10.0f }; // Camera position
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };      // Camera looking at point
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };          // Camera up vector (rotation towards target)
    camera.fovy = 45.0f;                                // Camera field-of-view Y
    camera.projection = CAMERA_PERSPECTIVE;             // Camera projection type

    // Define box dimensions and position
    Vector3 boxPosition = { 0.0f, 1.0f, 0.0f }; // Box position (y = 1.0f places it on the grid)
    Vector3 boxSize = { 2.0f, 2.0f, 2.0f };     // Box size
    Color boxColor = RED;                       // Box color

    // Grid parameters
    i32 gridSize = 2000;        // Grid size (number of lines in each direction)
    float gridSpacing = 1.0f; // Space between grid lines
    // Color gridColor = GRAY;   // Grid color

    // Camera parameters for following the box
    Vector3 cameraOffset = { 10.0f, 10.0f, 10.0f }; // Camera offset from box

    // Circle motion parameters
    float radius = 8.0f;        // Radius of the circular path
    float rotationSpeed = 0.5f; // Rotation speed (radians per second)
    float angle = 0.0f;         // Current angle


    while (!WindowShouldClose()) // Detect window close button or ESC key
    {
        // Update box position to move in a circle on the XZ plane
        float dt = GetFrameTime();

        // Base speed; hold Left Shift to move faster
        float speed = (IsKeyDown(KEY_LEFT_SHIFT) ? 10.0f : 5.0f) * dt;

        // Gather movement intent
        Vector3 move = { 0 };

        // Forward/back on Z
        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)){
            move.z -= 1.0f;
        }
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  move.z += 1.0f;

        // Left/right on X
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  move.x -= 1.0f;
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) move.x += 1.0f;

        // Up/down on Y (optional; comment out to keep constant height)
        if (IsKeyDown(KEY_SPACE))                     move.y += 1.0f;
        if (IsKeyDown(KEY_LEFT_CONTROL))              move.y -= 1.0f;

        // Normalize so diagonals aren't faster
        float len = sqrtf(move.x*move.x + move.y*move.y + move.z*move.z);
        if (len > 0.0f) {
            move.x /= len; move.y /= len; move.z /= len;
        }

        // Apply movement
        boxPosition.x += move.x * speed;
        boxPosition.z += move.z * speed;

        // Keep the box on/above the grid (y = 1.0f baseline)
        boxPosition.y = fmaxf(1.0f, boxPosition.y + move.y * speed);

        // Update camera position to follow the box
        camera.position.x = boxPosition.x + cameraOffset.x;
        camera.position.y = boxPosition.y + cameraOffset.y;
        camera.position.z = boxPosition.z + cameraOffset.z;

        // Make camera look at the box
        camera.target = boxPosition;


        if (IsKeyPressed(KEY_SPACE)) {
            // robot.paused = !robot.paused;
        }

        // if (IsKeyPressed(KEY_P)) {
        //     Vector3d push = { 1.0, 2.0, 0.0 };
        //     ENU fake_measurement = robot.frames.local_frame.pos + push;
        //     Ecef ecef = cppmap3d::enu2ecef(fake_measurement, robot.frames.local_frame.origin);
        //     LLH llh = cppmap3d::ecef2geodetic(ecef);
        //     frames_update_based_on_measurement(robot.frames, llh);
        // }
        //
        if (IsKeyPressed(KEY_O)) {
            save_position_to_file();
        }

        // Draw
        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(camera);
        DrawGrid(2000, 1.0f);

        //
        // Draw a red box
        DrawCube(boxPosition, boxSize.x, boxSize.y, boxSize.z, boxColor);
        // Draw box wireframe for better visibility
        DrawCubeWires(boxPosition, boxSize.x, boxSize.y, boxSize.z, BLACK);

        // Draw the circular path
        // for (int i = 0; i < 36; i++) {
        //     float a1 = (float)i * 10.0f * DEG2RAD;
        //     float a2 = (float)(i + 1) * 10.0f * DEG2RAD;
        //
        //     Vector3 point1 = { radius * cosf(a1), 0.05f, radius * sinf(a1) };
        //     Vector3 point2 = { radius * cosf(a2), 0.05f, radius * sinf(a2) };
        //
        //     DrawLine3D(point1, point2, DARKGRAY);
        // }

        // Draw axes
        DrawLine3D((Vector3){ 0.0f, 0.0f, 0.0f }, (Vector3){ 5.0f, 0.0f, 0.0f }, RED);   // X axis
        DrawLine3D((Vector3){ 0.0f, 0.0f, 0.0f }, (Vector3){ 0.0f, 5.0f, 0.0f }, GREEN); // Y axis
        DrawLine3D((Vector3){ 0.0f, 0.0f, 0.0f }, (Vector3){ 0.0f, 0.0f, 5.0f }, BLUE);  // Z axis

        EndMode3D();

        // Draw some UI text
        DrawFPS(10, 10);
        draw_log_line(1, "World: (%.1f, %.1f, %.1f) ", boxPosition.x, boxPosition.y, boxPosition.z);
        // draw_log_line(2, "Local Position: %.2f, %.2f, %.2f", robot.frames.local_frame.pos.east(),
        //     robot.frames.local_frame.pos.north(), robot.frames.local_frame.pos.up());
        //
        // draw_log_line(3, "Global Position: %.2f, %.2f, %.2f", robot.frames.global_frame.pos.x(),
        //     robot.frames.global_frame.pos.y(), robot.frames.global_frame.pos.z());
        //
        // draw_log_line(4, "Velocity: Lin[%.2f, %.2f, %.2f] Ang[%.2f, %.2f, %.2f] Acc:[%.2f)",
        //     robot.pose_state.velocity.linear_vel.x(), robot.pose_state.velocity.linear_vel.y(),
        //     robot.pose_state.velocity.linear_vel.z(), robot.pose_state.velocity.angular_vel.x(),
        //     robot.pose_state.velocity.angular_vel.y(), robot.pose_state.velocity.angular_vel.z());

        EndDrawing();
    }

    // De-Initialization
    CloseWindow(); // Close window and OpenGL context

    return 0;
}

