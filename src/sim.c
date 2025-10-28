/* ========================================================================
   $File: sim.c $
   $Creator: Casey Muratori (ported to SDL3; C version) $
   $Notice: (C) Copyright 2014 by Molly Rocket, Inc. All Rights Reserved. $
   ======================================================================== */

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdio.h>
#include <stdint.h>
#include <sys/mman.h>

// NOTE: MAP_ANONYMOUS is not defined on macOS and some UNIX systems.
// On most of those systems, one can use MAP_ANON instead.
#ifndef MAP_ANONYMOUS
#define MAP_ANONYMOUS MAP_ANON
#endif

#define internal        static
#define local_persist   static
#define global_variable static

typedef int8_t   int8;
typedef int16_t  int16;
typedef int32_t  int32;
typedef int64_t  int64;

typedef uint8_t  uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef uint64_t uint64;

typedef struct sdl_offscreen_buffer
{
    // NOTE(casey): Pixels are always 32-bits wide, Memory Order BB GG RR AA (little-endian)
    SDL_Texture *Texture;
    void *Memory;
    int Width;
    int Height;
    int Pitch;
} sdl_offscreen_buffer;

typedef struct sdl_window_dimension
{
    int Width;
    int Height;
} sdl_window_dimension;

global_variable sdl_offscreen_buffer GlobalBackbuffer;

/* ---------- Forward declarations ---------- */
internal void SDLResizeTexture(sdl_offscreen_buffer *Buffer,
                               SDL_Renderer *Renderer,
                               int Width, int Height);
internal void SDLUpdateWindow(SDL_Window *Window, SDL_Renderer *Renderer,
                              sdl_offscreen_buffer Buffer);
internal void RenderWeirdGradient(sdl_offscreen_buffer Buffer,
                                  int BlueOffset, int GreenOffset);
/* ------------------------------------------ */

internal sdl_window_dimension
SDLGetWindowDimension(SDL_Window *Window)
{
    sdl_window_dimension Result;
    Result.Width  = 0;
    Result.Height = 0;

    SDL_GetWindowSize(Window, &Result.Width, &Result.Height);
    return Result;
}

internal void
RenderWeirdGradient(sdl_offscreen_buffer Buffer, int BlueOffset, int GreenOffset)
{
    uint8 *Row = (uint8 *)Buffer.Memory;
    for (int Y = 0; Y < Buffer.Height; ++Y)
    {
        uint32 *Pixel = (uint32 *)Row;
        for (int X = 0; X < Buffer.Width; ++X)
        {
            uint8 Blue  = (uint8)(X + BlueOffset);
            uint8 Green = (uint8)(Y + GreenOffset);

            // Make pixels fully opaque (alpha = 255) so the texture isn’t transparent.
            *Pixel++ = 0xFF000000u | ((uint32)Green << 8) | (uint32)Blue;
        }
        Row += Buffer.Pitch;
    }
}

internal void
SDLResizeTexture(sdl_offscreen_buffer *Buffer, SDL_Renderer *Renderer,
                 int Width, int Height)
{
    int BytesPerPixel = 4;

    if (Buffer->Memory)
    {
        munmap(Buffer->Memory,
               (size_t)Buffer->Width * (size_t)Buffer->Height * (size_t)BytesPerPixel);
        Buffer->Memory = NULL;
    }
    if (Buffer->Texture)
    {
        SDL_DestroyTexture(Buffer->Texture);
        Buffer->Texture = NULL;
    }

    Buffer->Texture = SDL_CreateTexture(Renderer,
                                        SDL_PIXELFORMAT_ARGB8888,
                                        SDL_TEXTUREACCESS_STREAMING,
                                        Width,
                                        Height);
    if (!Buffer->Texture)
    {
        SDL_Log("SDL_CreateTexture failed: %s", SDL_GetError());
    }
    else
    {
        // Ensure no blending makes it invisible; we draw fully-opaque pixels anyway.
        SDL_SetTextureBlendMode(Buffer->Texture, SDL_BLENDMODE_NONE);
    }

    Buffer->Width  = Width;
    Buffer->Height = Height;
    Buffer->Pitch  = Width * BytesPerPixel;

    Buffer->Memory = mmap(0,
                          (size_t)Width * (size_t)Height * (size_t)BytesPerPixel,
                          PROT_READ | PROT_WRITE,
                          MAP_PRIVATE | MAP_ANONYMOUS,
                          -1,
                          0);
    if (Buffer->Memory == MAP_FAILED)
    {
        Buffer->Memory = NULL;
        SDL_Log("mmap failed while allocating backbuffer");
    }
}

internal void
SDLUpdateWindow(SDL_Window *Window, SDL_Renderer *Renderer, sdl_offscreen_buffer Buffer)
{
    (void)Window; // kept for parity with original signature

    SDL_UpdateTexture(Buffer.Texture, NULL, Buffer.Memory, Buffer.Pitch);

    // Optional but nice: clear before drawing the new frame.
    SDL_SetRenderDrawColor(Renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(Renderer);

    SDL_RenderTexture(Renderer, Buffer.Texture, NULL, NULL);
    SDL_RenderPresent(Renderer);
}

internal bool
HandleEvent(SDL_Event *Event)
{
    bool ShouldQuit = false;

    switch (Event->type)
    {
        case SDL_EVENT_QUIT:
        {
            printf("SDL_EVENT_QUIT\n");
            ShouldQuit = true;
        } break;

        case SDL_EVENT_WINDOW_RESIZED:
        {
            SDL_Window   *Window   = SDL_GetWindowFromID(Event->window.windowID);
            SDL_Renderer *Renderer = (Window ? SDL_GetRenderer(Window) : NULL);
            printf("SDL_EVENT_WINDOW_RESIZED (%d, %d)\n",
                   Event->window.data1, Event->window.data2);

            if (Renderer)
            {
                SDLResizeTexture(&GlobalBackbuffer, Renderer,
                                 Event->window.data1, Event->window.data2);
            }
        } break;

        case SDL_EVENT_WINDOW_FOCUS_GAINED:
        {
            printf("SDL_EVENT_WINDOW_FOCUS_GAINED\n");
        } break;

        case SDL_EVENT_WINDOW_EXPOSED:
        {
            SDL_Window   *Window   = SDL_GetWindowFromID(Event->window.windowID);
            SDL_Renderer *Renderer = (Window ? SDL_GetRenderer(Window) : NULL);
            if (Renderer)
            {
                SDLUpdateWindow(Window, Renderer, GlobalBackbuffer);
            }
        } break;

        default: break;
    }

    return ShouldQuit;
}

int main(int argc, char *argv[])
{
    (void)argc; (void)argv;

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return -1;
    }

    SDL_Window *Window = SDL_CreateWindow("Handmade Hero (SDL3)", 640, 480, SDL_WINDOW_RESIZABLE);
    if (!Window)
    {
        SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
        SDL_Quit();
        return -1;
    }

    SDL_Renderer *Renderer = SDL_CreateRenderer(Window, NULL);
    if (!Renderer)
    {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        SDL_DestroyWindow(Window);
        SDL_Quit();
        return -1;
    }

    sdl_window_dimension Dimension = SDLGetWindowDimension(Window);
    SDLResizeTexture(&GlobalBackbuffer, Renderer, Dimension.Width, Dimension.Height);

    bool Running = true;
    int XOffset = 0;
    int YOffset = 0;

    while (Running)
    {
        SDL_Event Event;
        while (SDL_PollEvent(&Event))
        {
            if (HandleEvent(&Event))
            {
                Running = false;
            }
        }

        RenderWeirdGradient(GlobalBackbuffer, XOffset, YOffset);
        SDLUpdateWindow(Window, Renderer, GlobalBackbuffer);

        ++XOffset;
        YOffset += 2;
    }

    if (GlobalBackbuffer.Texture)
    {
        SDL_DestroyTexture(GlobalBackbuffer.Texture);
        GlobalBackbuffer.Texture = NULL;
    }
    if (GlobalBackbuffer.Memory)
    {
        munmap(GlobalBackbuffer.Memory,
               (size_t)GlobalBackbuffer.Pitch * (size_t)GlobalBackbuffer.Height);
        GlobalBackbuffer.Memory = NULL;
    }

    SDL_DestroyRenderer(Renderer);
    SDL_DestroyWindow(Window);
    SDL_Quit();
    return 0;
}

