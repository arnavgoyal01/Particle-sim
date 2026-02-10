#include <cmath>
#include <ctime>
#include <math.h>
#include <raylib.h>
#define HEIGHT 600
#define WIDTH 900
#define NUM_PARTICLES 500

struct particle {
  float x;
  float y;
  float r;
  Color c;

  float Vx;
  float Vy;
};

using Particle = particle;
Particle particles[NUM_PARTICLES];

void InitParticles();
void UpdateParticles();
void CollideParticles();
void reflection(Particle &particle, Vector2 reference);
void DrawParticles();

void UpdateParticlePosition(Particle &particle);
void DrawParticle(Particle &particle);

int main(void) {
  InitWindow(WIDTH, HEIGHT, "raylib [core] example - basic window");

  InitParticles();
  SetTargetFPS(60);
  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(BLACK);
    UpdateParticles();
    CollideParticles();
    DrawParticles();
    DrawFPS(5, 50);
    EndDrawing();
  }

  CloseWindow();

  return 0;
}

void InitParticles() {
  SetRandomSeed(time(NULL));

  float radius = GetRandomValue(10, 15);
  for (int i = 0; i < NUM_PARTICLES; i++) {
    // radius = GetRandomValue(10, 15);
    auto &p = particles[i];
    p.x = GetRandomValue(radius, WIDTH - radius);
    p.y = GetRandomValue(radius, HEIGHT - radius);
    p.c = RED;
    p.r = radius;
    p.Vx = GetRandomValue(-5, 5);
    p.Vy = GetRandomValue(-5, 5);
  }
}

void UpdateParticles() {
  for (int i = 0; i < NUM_PARTICLES; i++) {
    UpdateParticlePosition(particles[i]);
  }
}

void DrawParticles() {
  for (int i = 0; i < NUM_PARTICLES; i++) {
    DrawParticle(particles[i]);
  }
}

void CollideParticles() {
  for (int i = 0; i < NUM_PARTICLES; i++) {
    for (int j = i + 1; j < NUM_PARTICLES; j++) {
      auto &p1 = particles[i];
      auto &p2 = particles[j];

      if (CheckCollisionCircles({p1.x, p1.y}, p1.r, {p2.x, p2.y}, p2.r)) {
        // correct for any overlap

        auto dx = p1.x - p2.x;
        auto dy = p1.y - p2.y;
        auto d = sqrt(dx * dx + dy * dy);

        auto nx = dx / d;
        auto ny = dy / d;
        auto overlap = p1.r + p2.r - d;

        p2.x = p2.x - 0.5 * overlap * nx;
        p2.y = p2.y - 0.5 * overlap * ny;

        p1.x = p1.x + 0.5 * overlap * nx;
        p1.y = p1.y + 0.5 * overlap * ny;

        // do collision stuff

        auto tx = -ny;
        auto ty = nx;

        auto v1n = nx * p1.Vx + ny * p1.Vy;
        auto v1t = tx * p1.Vx + ty * p1.Vy;
        auto v2n = nx * p2.Vx + ny * p2.Vy;
        auto v2t = tx * p2.Vx + ty * p2.Vy;

        auto vFlip = v2n;
        v2n = v1n;
        v1n = vFlip;

        p1.Vx = v1n * nx + v1t * tx;
        p1.Vy = v1n * ny + v1t * ty;
        p2.Vx = v2n * nx + v2t * tx;
        p2.Vy = v2n * ny + v2t * ty;
      }
    }
  }
}

void reflection(Particle &particle, Vector2 reference) {
  auto dot = particle.Vx * reference.x + particle.Vy * reference.y;
  auto den = pow(reference.x, 2) + pow(reference.y, 2);
  auto fra = 2 * dot / den;
  particle.Vx = fra * reference.x - particle.Vx;
  particle.Vy = fra * reference.y - particle.Vy;
}

void UpdateParticlePosition(Particle &particle) {
  particle.x += particle.Vx;
  particle.y += particle.Vy;
  particle.c = RED;

  float y = particle.y;
  float x = particle.x;
  float r = particle.r;

  if (y < r or y > HEIGHT - r) {
    particle.Vy = -particle.Vy;
    if (y < r)
      particle.y = r;
    else
      particle.y = HEIGHT - r;
  }

  if (x < r or x > WIDTH - r) {
    particle.Vx = -particle.Vx;
    if (x < r)
      particle.x = r;
    else
      particle.x = WIDTH - r;
  }
}

void DrawParticle(Particle &particle) {
  DrawCircle(particle.x, particle.y, particle.r, particle.c);
}
