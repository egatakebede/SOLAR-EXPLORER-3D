#pragma once

#include "Camera.h"

struct App {
    Camera camera;
    bool paused = false;
    float speed = 1.0f;
    bool leftDown = false;
    bool rightDown = false;
    double lastX = 0.0;
    double lastY = 0.0;
    int selectedIndex = 3;
    bool orbitsVisible = true;
    bool lightingEnabled = true;
    bool texturesEnabled = true;
    bool followCamera = false;
    bool tourEnabled = false;
    bool sizeView = false;
    bool orthographic = false;
    bool resetRequested = false;
    bool reverseTime = false;
    bool labelsVisible = true;
    bool asteroidsVisible = true;
    bool wireframe = false;
    bool ambientEnabled = true;
    bool diffuseEnabled = true;
    bool specularEnabled = true;
    bool cityLightsEnabled = true;
    bool bloomEnabled = true;
    bool quizEnabled = false;
    bool workshopEnabled = false;
    bool eclipseLabEnabled = false;
    bool screenshotRequested = false;
    bool clickCandidate = false;
    bool pendingPick = false;
    double clickX = 0.0;
    double clickY = 0.0;
    double pressX = 0.0;
    double pressY = 0.0;
    float elapsedDays = 0.0f;
    float tourElapsed = 0.0f;
    int quizTarget = 1;
    int quizScore = 0;
    int quizAttempts = 0;
};
