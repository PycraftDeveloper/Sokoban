#pragma once

#include <vector>

class FireworkSparkParticle;

class Particle {
public:
	float Velocity[2];
	float CenterPosition[2];

	Particle(float* newVelocity, float* newCenter);

	void Compute(float Time);
};

class FireworkEffect {
private:
	std::vector<Particle*> Particles;

	FireworkSparkParticle* ParticleShape;

public:
	float Color[4];
private:
	unsigned int ParticleCount;

public:
	FireworkEffect();
	~FireworkEffect();
	bool Render();
};