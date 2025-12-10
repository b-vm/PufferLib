#include <stdlib.h>
#include <string.h>
#include "raylib.h"

const unsigned char NOOP = 0;
const unsigned char DOWN = 1;
const unsigned char UP = 2;
const unsigned char LEFT = 3;
const unsigned char RIGHT = 4;

const unsigned char EMPTY = 0;
const unsigned char AGENT = 1;
const unsigned char TARGET = 2;

typedef struct {
    float perf;
    float score;
    float episode_return;
    float episode_length;
    float n;
} Log;

typedef struct {
    Log log;
    unsigned char* observations;
    int* actions;
    float* rewards;
    unsigned char* terminals;
    int size;
    int tick;
    int r;
    int c;
    int num_targets;
    int targets_hit;
    float episode_return;
} Milling2D;

void add_log(Milling2D* env) {
    env->log.perf += ((float)env->targets_hit/env->num_targets);
    env->log.score += env->episode_return;
    env->log.episode_length += env->tick;
    env->log.episode_return += env->episode_return;
    env->log.n++;
}

void c_reset(Milling2D* env) {
    int tiles = env->size*env->size;
    memset(env->observations, EMPTY, tiles*sizeof(unsigned char));
    env->observations[tiles/2] = AGENT;
    env->r = env->size/2;
    env->c = env->size/2;
    env->tick = 0;
    int num_targets = 0;
    for (size_t i = 0; i < tiles; i++)
    {
        if (i == tiles/2) {
            continue;
        }

        float randf = rand() / (float)RAND_MAX; 
        if (randf < 0.1) {
            env->observations[i] = TARGET;
            num_targets++;
        }
    }
    env->num_targets = num_targets;
    env->targets_hit = 0;
    env->episode_return = 0;
    
}

void c_step(Milling2D* env) {
    env->tick += 1;

    int action = env->actions[0];
    env->terminals[0] = 0;
    env->rewards[0] = 0;

    env->observations[env->r*env->size + env->c] = EMPTY;

    if (action == DOWN) {
        env->r += 1;
    } else if (action == RIGHT) {
        env->c += 1;
    } else if (action == UP) {
        env->r -= 1;
    } else if (action == LEFT) {
        env->c -= 1;
    }

    if (env->tick > 5*env->size 
            || env->r < 0
            || env->c < 0
            || env->r >= env->size
            || env->c >= env->size) {
        env->terminals[0] = 1;
        env->rewards[0] = -1.0;
        env->episode_return += env->rewards[0];
        add_log(env);
        c_reset(env);
        return;
    }

    int pos = env->r*env->size + env->c;
    if (env->observations[pos] == TARGET) {
        env->targets_hit++;
        env->rewards[0] = 1.0;
        env->episode_return += env->rewards[0];

        if (env->targets_hit == env->num_targets) {
            env->terminals[0] = 1;
            env->rewards[0] += 1.0;
            env->episode_return += 1.0;
            add_log(env);
            c_reset(env);
            return;
        }

    }

    env->observations[pos] = AGENT;
}

void c_render(Milling2D* env) {
    if (!IsWindowReady()) {
        InitWindow(64*env->size, 64*env->size, "PufferLib Milling2D");
        SetTargetFPS(5);
    }

    if (IsKeyDown(KEY_ESCAPE)) {
        exit(0);
    }

    BeginDrawing();
    ClearBackground((Color){6, 24, 24, 255});

    int px = 64;
    for (int i = 0; i < env->size; i++) {
        for (int j = 0; j < env->size; j++) {
            int tex = env->observations[i*env->size + j];
            if (tex == EMPTY) {
                continue;
            }
            Color color = (tex == AGENT) ? (Color){0, 187, 187, 255} : (Color){187, 0, 0, 255};
            DrawRectangle(j*px, i*px, px, px, color);
        }
    }

    EndDrawing();
}

void c_close(Milling2D* env) {
    if (IsWindowReady()) {
        CloseWindow();
    }
}
