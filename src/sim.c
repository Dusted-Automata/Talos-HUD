#include "sim.h"
#include "socket.c"


#define SCREEN_WIDTH 2000
#define SCREEN_HEIGHT 2000
#define ROBOT_SIZE 20.0
#define TARGET_FPS 500


void
draw_absolute_grid(Camera2D camera, float gridStep)
{
    Vector2 zero = { 0, 0 };
    Vector2 topLeft = GetScreenToWorld2D(zero, camera);
    Vector2 screen = { SCREEN_WIDTH, SCREEN_HEIGHT };
    Vector2 bottomRight = GetScreenToWorld2D(screen, camera);

    for (float x = floorf(topLeft.x / gridStep) * gridStep; x < bottomRight.x; x += gridStep) {
        Vector2 start = { x, topLeft.y };
        Vector2 end = { x, bottomRight.y };
        DrawLineV(start, end, (x == 0) ? RED : LIGHTGRAY);
    }

    for (float y = floorf(topLeft.y / gridStep) * gridStep; y < bottomRight.y; y += gridStep) {
        Vector2 start = { topLeft.x, y };
        Vector2 end = { bottomRight.x, y };
        DrawLineV(start, end, (y == 0) ? RED : LIGHTGRAY);
    }
}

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

draw_robot()
{
    Eigen::Matrix3d R = robot.frames.local_frame.orientation.rotation();
    double yaw = atan2(R(1, 0), R(0, 0));
    Vector2 pos = { (float)(robot.frames.local_frame.pos.east()),
        (float)(-robot.frames.local_frame.pos.north()) };
    if (robot.heading.heading_accuracy > 30.0) {
        DrawCircleV(pos, 0.15, RED);
    } else {
        DrawCircleV(pos, 0.15, SKYBLUE);
    }
    Vector2 end_pos = { (float)(0.5), 0 };
    end_pos = Vector2Rotate(end_pos, -yaw);
    end_pos = { end_pos.x + pos.x, end_pos.y + pos.y };
    DrawLineEx(pos, end_pos, 0.05, PURPLE);
}




int
main(void)
{
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "3D Box with Ground Grid");
    SetTargetFPS(TARGET_FPS);

    // Define the camera to look into our 3D world
    Camera2D camera = { 0 };
    camera.target = (Vector2){ 0.0f, 0.0f};      // Camera looking at point
    camera.offset = { .x = SCREEN_WIDTH / 2.0f, .y = SCREEN_HEIGHT / 2.0f };
    camera.zoom = 30.0f;

    while (!WindowShouldClose()) // Detect window close button or ESC key
    {
        // Update box position to move in a circle on the XZ plane
        float dt = GetFrameTime();

        Vector2 pos = { (float)(robot.frames.local_frame.pos.east()),
            (float)(-robot.frames.local_frame.pos.north()) };
        camera.target = pos;

        float wheel = GetMouseWheelMove();
        if (wheel != 0) {
            Vector2 mouseWorldPos = GetScreenToWorld2D(GetMousePosition(), camera);
            // camera.offset = GetMousePosition();
            // camera.target = mouseWorldPos;

            float scaleFactor = 1.0f + (0.25f * fabsf(wheel));
            camera.zoom *= (wheel > 0) ? scaleFactor : 1.0f / scaleFactor;
            camera.zoom = Clamp(camera.zoom, 0.125f, 254.0f);
        }

        // Forward/back on Z
        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)){
        }
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN));

        // Left/right on X
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT));
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT));

        // Up/down on Y (optional; comment out to keep constant height)
        if (IsKeyDown(KEY_LEFT_CONTROL));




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

        BeginMode2D(camera);

        float gridStep = 5.0f;
        draw_absolute_grid(camera, gridStep);


        for (size_t i = 0; i < path.global_path.size(); i++) {
            // ENU waypoint = cppmap3d::ecef2enu(path[i].point, robot.frames.local_frame.origin);
            ENU waypoint = path.global_path[i].local_point;
            DrawCircleV({ (float)waypoint.east(), (float)-waypoint.north() }, 0.5f, GREEN);
        }

        for (size_t i = 0; i < path.local_path.size(); i++) {
            // ENU waypoint = cppmap3d::ecef2enu(path[i].point, robot.frames.local_frame.origin);
            ENU waypoint = path.local_path[i].local_point;
            DrawCircleV({ (float)waypoint.east(), (float)-waypoint.north() }, 0.1f, BLUE);
        }

        ENU waypoint = path.local_path.next().local_point;
        DrawCircleV({ (float)waypoint.east(), (float)-waypoint.north() }, 0.25f, ORANGE);

        draw_robot();

        EndMode2D();

        // Draw some UI text
        DrawFPS(10, 10);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}

