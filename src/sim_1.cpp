// void
// showcaseTrajectory(Pose_State state, Control_Sequence controls, double dt, float thickness, Color color)
// {
//     Eigen::Matrix3d traj_R = state.orientation.rotation();
//     Ecef traj_pos = state.position;
//     Vector3d to_front = { 1.0, 0.0, 0.0 };
//     to_front = traj_R * to_front;
//     traj_pos += to_front;
//     // traj_pos.y() += 0.5;
//     for (auto control : controls) {
//
//         // Linear_Velocity lv = traj_R * control.linear * dt;
//         Eigen::AngleAxisd yaw_rotation(Eigen::AngleAxisd((control.angular.z() * dt), Vector3d::UnitZ()));
//         traj_R = traj_R * yaw_rotation;
//         // traj_R.normalize();
//         Linear_Velocity lv = traj_R * control.linear * dt;
//
//         DrawLineEx({ (float)traj_pos.x(), (float)-traj_pos.y() },
//             { (float)(traj_pos.x() + lv.x()), (float)(-traj_pos.y() - lv.y()) }, thickness, color);
//         traj_pos = traj_pos + lv;
//     }
// }

void
Sim_Display::draw_robot()
{
    Eigen::Matrix3d R = robot.frames.local_frame.orientation.rotation();
    double yaw = atan2(R(1, 0), R(0, 0));
    Vector2 pos = { static_cast<float>(robot.frames.local_frame.pos.east()),
        static_cast<float>(-robot.frames.local_frame.pos.north()) };
    if (robot.heading.heading_accuracy > 30.0) {
        DrawCircleV(pos, 0.15, RED);
    } else {
        DrawCircleV(pos, 0.15, SKYBLUE);
    }
    Vector2 end_pos = { static_cast<float>(0.5), 0 };
    end_pos = Vector2Rotate(end_pos, -yaw);
    end_pos = { end_pos.x + pos.x, end_pos.y + pos.y };
    DrawLineEx(pos, end_pos, 0.05, PURPLE);
}


void
Sim_Display::display()
{
    while (!WindowShouldClose()) {

        Vector2 pos = { static_cast<float>(robot.frames.local_frame.pos.east()),
            static_cast<float>(-robot.frames.local_frame.pos.north()) };
        camera.target = pos;

        // if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        //     Vector2 delta = GetMouseDelta();
        //     delta = Vector2Scale(delta, -1.0f / camera.zoom);
        //     camera.target = Vector2Add(camera.target, delta);
        // }

        float wheel = GetMouseWheelMove();
        if (wheel != 0) {
            Vector2 mouseWorldPos = GetScreenToWorld2D(GetMousePosition(), camera);
            // camera.offset = GetMousePosition();
            // camera.target = mouseWorldPos;

            float scaleFactor = 1.0f + (0.25f * fabsf(wheel));
            camera.zoom *= (wheel > 0) ? scaleFactor : 1.0f / scaleFactor;
            camera.zoom = Clamp(camera.zoom, 0.125f, 254.0f);
        }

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

        hud();

        EndDrawing();
    }
    CloseWindow();
}

// void
// Sim_Display::hud()
// {
//
//     { // just logging stuff top left of the screen
//         const double currentTime = GetTime();
//         const Vector2 mousePos = GetMousePosition();
//         const Vector2 mouseWorldPos = GetScreenToWorld2D(mousePos, camera);
//
//         // const auto R = robot.frames.local_frame.orientation.rotation();
//         const auto R = robot.frames.local_frame.orientation;
//         // const Ecef ecef_pos = wgsned2ecef_d({ mouseWorldPos.x, -mouseWorldPos.y, 0 },
//         // robot.frames.local_frame.origin);
//         const Ecef ecef_pos = cppmap3d::ned2ecef({ mouseWorldPos.x, -mouseWorldPos.y, 0 },
//             robot.frames.local_frame.origin);
//
//         const double yaw = convert_to_positive_radians(atan2(R(1, 0), R(0, 0)));
//
//         draw_log_line(0, "World: (%.1f, %.1f, %.1f) Zoom: %.2f Time: %.2f", ecef_pos.x(), ecef_pos.y(), ecef_pos.z(),
//             camera.zoom, currentTime);
//
//         draw_log_line(1, "X: %.2f %.2f %.2f | Y: %.2f %.2f %.2f | Z: %.2f %.2f %.2f | YAW: %.1f°", R(0, 0), R(0, 1),
//             R(0, 2), R(1, 0), R(1, 1), R(1, 2), R(2, 0), R(2, 1), R(2, 2), yaw * RAD2DEG);
//
//         draw_log_line(2, "Local Position: %.2f, %.2f, %.2f", robot.frames.local_frame.pos.east(),
//             robot.frames.local_frame.pos.north(), robot.frames.local_frame.pos.up());
//
//         draw_log_line(3, "Global Position: %.2f, %.2f, %.2f", robot.frames.global_frame.pos.x(),
//             robot.frames.global_frame.pos.y(), robot.frames.global_frame.pos.z());
//
//         draw_log_line(4, "Velocity: Lin[%.2f, %.2f, %.2f] Ang[%.2f, %.2f, %.2f] Acc:[%.2f)",
//             robot.pose_state.velocity.linear_vel.x(), robot.pose_state.velocity.linear_vel.y(),
//             robot.pose_state.velocity.linear_vel.z(), robot.pose_state.velocity.angular_vel.x(),
//             robot.pose_state.velocity.angular_vel.y(), robot.pose_state.velocity.angular_vel.z());
//     }
// }
