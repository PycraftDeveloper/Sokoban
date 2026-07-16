#include <glm/gtc/type_ptr.hpp>

#include "FireworkSparkParticle.hpp"
#include "Display.hpp"

void FireworkSparkParticle::Render(glm::mat4 TransformMatrix) {
	if (GeometryChanged) {
		GeometryChanged = false;

		std::vector<Vertex> VertexBufferData;

		float minAngle = asin(1.0f / Radius);
		unsigned int InternalPointCount = std::max(3, static_cast<int>(1 + (Constants::TAU / minAngle) * Constants::SHAPE_QUALITY));
		float angleStep = Constants::TAU / InternalPointCount;

		unsigned int outer_radius = Radius;

		// Reserve the exact number of vertices upfront
		size_t vertexCount = InternalPointCount * 2 + 2;
		VertexBufferData.resize(vertexCount);

		float cx = Center[0];
		float cy = Center[1];
		float cosStep = std::cos(angleStep);
		float sinStep = std::sin(angleStep);
		float cosA = std::cos(0);
		float sinA = std::sin(0);

		Vertex* v = VertexBufferData.data();
		auto& v1 = VertexBufferData[1];
		v1.x = cx; v1.y = cy;

		const Vertex Center = VertexBufferData[1];
		for (unsigned int i = 0; i < InternalPointCount; ++i) {
			v[0].x = outer_radius * cosA + cx;
			v[0].y = outer_radius * sinA + cy;

			v[1] = Center; // center vertex
			v += 2;

			float new_cosA = cosA * cosStep - sinA * sinStep;
			float new_sinA = sinA * cosStep + cosA * sinStep;
			cosA = new_cosA;
			sinA = new_sinA;
		}

		// Close the shape by repeating the first pair
		VertexBufferData[vertexCount - 2] = VertexBufferData[0];
		VertexBufferData[vertexCount - 1] = VertexBufferData[1];

		glBindVertexArray(vao);
		glBindBuffer(GL_ARRAY_BUFFER, vbo);
		glBufferData(GL_ARRAY_BUFFER, VertexBufferData.size() * sizeof(Vertex), VertexBufferData.data(), GL_STATIC_DRAW);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);

		VertexBufferSize = VertexBufferData.size();
	}

	bool DoBlend = Color[3] != 1.0f;

	if (DoBlend) {
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glEnable(GL_BLEND);
	}

	Registry::ParticleShaderInstance->Use();

	glUniform4fv(glGetUniformLocation(Registry::ParticleShaderInstance->Get(),
		"FillColor"),
		1, Color);

	glUniformMatrix4fv(glGetUniformLocation(Registry::ParticleShaderInstance->Get(),
		"TransformMatrix"),
		1, GL_FALSE, glm::value_ptr(TransformMatrix));

	glBindVertexArray(vao);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, static_cast<GLsizei>(VertexBufferSize));

	if (DoBlend) {
		glDisable(GL_BLEND);
	}
}