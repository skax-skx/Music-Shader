#include "../include/raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define W 800
#define H 600
#define MIN(a,b) (((a)<(b))?(a):(b))

int main(int argc, char**argv) {
    InitWindow(W, H, "Music visualizer");
    SetTargetFPS(60);

    Music music;
    Wave wave;
    float *samples;

    if (argc > 1) {
        // Audio load
        InitAudioDevice();
        music = LoadMusicStream(argv[1]);
        // Load samples to know it
        wave = LoadWave(argv[1]);
        samples = LoadWaveSamples(wave);
    } else {
        printf("Error: input file path to load");
        exit(1);
    }

    float time = 0;
    float smoothVolume = 0;
    PlayMusicStream(music);
    while (!WindowShouldClose()) {
        // Playing music
        UpdateMusicStream(music);

        // Pause and resume on space
        if (IsKeyPressed(KEY_SPACE)) {
            if (IsMusicStreamPlaying(music)) {
                PauseMusicStream(music);
            } else {
                ResumeMusicStream(music);
            }
        }

        // Drop file
        // TODO! normal drag & drop system to play music that way
        if (IsFileDropped()) {
            UnloadMusicStream(music);
            UnloadWave(wave);
            UnloadWaveSamples(samples);
            FilePathList files = LoadDroppedFiles();
            for (int i = 0; i < files.count; i++) {
                const char *filePath = files.paths[i];
                music = LoadMusicStream(filePath);
                wave = LoadWave(filePath);
                samples = LoadWaveSamples(wave);
                PlayMusicStream(music);
            }
            UnloadDroppedFiles(files);
        }

        // Get num of sample with GetMusicTimePlayed and calculate averageSum after that do the Lerp
        time = GetMusicTimePlayed(music);
        int n = (int)(time * wave.sampleRate) * wave.channels;
        float sum = 0;
        int iter = MIN(n + 1024, wave.channels * wave.frameCount);
        for (int i = n; i < iter; i++) {
            sum += samples[i] * samples[i];
        }
        float averageSum = 0;
        if (iter - n != 0) {
            averageSum = sqrtf(sum / (iter - n));
        }
        smoothVolume += (averageSum - smoothVolume) * 0.15f;

        Vector2 center = {
            .x = (int)(W/2),
            .y = (int)(H/2),
        };

        char text[64];
        snprintf(text, sizeof(text), "%.1f sec", GetMusicTimePlayed(music));

        // Rendering
        BeginDrawing();
        ClearBackground(GetColor(0x181818FF));
        DrawCircle(W/2, H/2, 50 + smoothVolume * 100, WHITE);
        // DrawRing(center, 30 + smoothVolume * 75, 50 + smoothVolume * 100, 0, 360, 100, WHITE);
        DrawText(text, W/2-25, H-50, 24, WHITE);
        EndDrawing();
    }

    // Unloading
    UnloadWave(wave);
    UnloadWaveSamples(samples);
    UnloadMusicStream(music);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
