#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "FireworkSparkParticle.hpp"
#include "Firework.hpp"
#include "Display.hpp"
#include "Registry.hpp"

Particle::Particle(float* newVelocity, float* newCenter) {
	Velocity[0] = newVelocity[0];
	Velocity[1] = newVelocity[1];
	CenterPosition[0] = newCenter[0];
	CenterPosition[1] = newCenter[1];
}

void Particle::Compute(float DeltaTime) {
	// Apply gravity (tweak 0.1f to taste)
	Velocity[1] += 100.0f * DeltaTime;

	// Apply drag to slow the particle
	Velocity[0] *= 0.99f;
	Velocity[1] *= 0.99f;

	// Update position
	CenterPosition[0] += Velocity[0] * DeltaTime;
	CenterPosition[1] += Velocity[1] * DeltaTime;
}

FireworkEffect::FireworkEffect() {
	ParticleCount = rand() % 50 + 25;

	// Generate random firework colour
	float Force = 100 + ((rand() % RAND_MAX) / static_cast<float>(RAND_MAX)) * 200;
	Color[0] = (rand() % 255) / 255.0f;
	Color[1] = (rand() % 255) / 255.0f;
	Color[2] = (rand() % 255) / 255.0f;
	Color[3] = 1.0f;

	float MinColorComponent = (1.0f - std::max({ Color[0], Color[1], Color[2] })) * 0.5f; // make fireworks pop! (cant have a black firework!)
	Color[0] += MinColorComponent;
	Color[1] += MinColorComponent;
	Color[2] += MinColorComponent;

	// Centre of firework
	float Center[2] = {
		static_cast<float>(200 + rand() % (Registry::DisplaySize[0] - 400)),
		static_cast<float>(200 + rand() % (Registry::DisplaySize[1] - 400)) };

	for (unsigned int i = 0; i < ParticleCount; i++) {
		float Velocity[2];
		Velocity[0] = sin(Constants::TAU * (i / static_cast<float>(ParticleCount))) * Force;
		Velocity[1] = cos(Constants::TAU * (i / static_cast<float>(ParticleCount))) * Force;
		Particle* NewParticle = new Particle(Velocity, Center);
		Particles.push_back(NewParticle);
	}

	ParticleShape = new FireworkSparkParticle();
	ParticleShape->SetRadius(rand() % 7 + 2.0f);

	float ParticleCenter[2] = { 0, 0 };
	ParticleShape->SetCenter(ParticleCenter);
}

FireworkEffect::~FireworkEffect() {
	for (unsigned int i = 0; i < Particles.size(); i++) {
		delete Particles[i];
	}

	Particles.clear();

	delete ParticleShape;
	ParticleShape = nullptr;
}

bool FireworkEffect::Render() {
	// Update color
	Color[3] -= 0.4f * Registry::DeltaTime; // Fade out over time
	ParticleShape->SetColor(Color);

	// Render particles
	for (unsigned int i = 0; i < Particles.size(); i++) {
		// Update that particle
		Particles[i]->Compute(Registry::DeltaTime);

		glm::mat4 TransformMatrix = glm::translate(
			glm::mat4(1.0f),
			glm::vec3(Particles[i]->CenterPosition[0],
				Particles[i]->CenterPosition[1],
				0.0f));

		TransformMatrix = glm::scale(TransformMatrix, glm::vec3(Color[3]));

		// Render particle geometry
		ParticleShape->Render(TransformMatrix);
	}

	return Color[3] <= 0.0f;
}