#include "RectangleShape.hpp"

#include "Constants.hpp"
#include "Registry.hpp"

#include "Display.hpp"

void RectangleShape::Render() {
	if (GeometryChanged) {
		GeometryChanged = false;

		std::vector<Vertex> VertexBufferData;

		float HalfWidth = Size[0] * 0.5f;
		float HalfHeight = Size[1] * 0.5f;

		float RotationSin = sin(Rotation);
		float RotationCos = cos(Rotation);

		if (CornerRadius != 0) {
			float radius = std::min((float)CornerRadius,
				std::min(HalfWidth, HalfHeight));

			unsigned int segments =
				std::max(3u, (unsigned int)(Constants::SHAPE_QUALITY * 4));

			float delta = (Constants::PI * 0.5f) / segments;

			float outer_w = Size[0];
			float outer_h = Size[1];

			float inner_w = outer_w - 2.0f * Width;
			float inner_h = outer_h - 2.0f * Width;

			float inner_radius = std::max(radius - Width, 0.0f);

			const Vertex centers[4] = {
				{-outer_w / 2 + radius, -outer_h / 2 + radius},
				{ outer_w / 2 - radius, -outer_h / 2 + radius},
				{ outer_w / 2 - radius,  outer_h / 2 - radius},
				{-outer_w / 2 + radius,  outer_h / 2 - radius}
			};

			const Vertex icenters[4] = {
				{-inner_w / 2 + inner_radius, -inner_h / 2 + inner_radius},
				{ inner_w / 2 - inner_radius, -inner_h / 2 + inner_radius},
				{ inner_w / 2 - inner_radius,  inner_h / 2 - inner_radius},
				{-inner_w / 2 + inner_radius,  inner_h / 2 - inner_radius}
			};

			const float startAngles[4] = {
				Constants::PI,
				Constants::PI * 1.5f,
				0.0f,
				Constants::PI * 0.5f
			};

			std::vector<Vertex> outerRing;
			std::vector<Vertex> innerRing;

			for (int corner = 0; corner < 4; ++corner) {
				float angle = startAngles[corner];

				for (unsigned int i = 0; i <= segments; ++i) {
					float x = cos(angle);
					float y = sin(angle);

					// outer
					float ox = centers[corner].x + radius * x;
					float oy = centers[corner].y + radius * y;

					float rox = RotationCos * ox - RotationSin * oy;
					float roy = RotationSin * ox + RotationCos * oy;

					outerRing.push_back({
						Center[0] + rox,
						Center[1] + roy
						});

					if (Width > 0) {
						float ix = icenters[corner].x + inner_radius * x;
						float iy = icenters[corner].y + inner_radius * y;

						float rix = RotationCos * ix - RotationSin * iy;
						float riy = RotationSin * ix + RotationCos * iy;

						innerRing.push_back({
							Center[0] + rix,
							Center[1] + riy
							});
					}

					angle += delta;
				}
			}

			if (Width == 0) {
				Vertex centerVertex = { Center[0], Center[1] };

				for (size_t i = 0; i < outerRing.size(); ++i) {
					size_t next = (i + 1) % outerRing.size();

					VertexBufferData.push_back(centerVertex);
					VertexBufferData.push_back(outerRing[i]);
					VertexBufferData.push_back(outerRing[next]);
				}
			}
			else {
				for (size_t i = 0; i < outerRing.size(); ++i) {
					size_t next = (i + 1) % outerRing.size();

					VertexBufferData.push_back(outerRing[i]);
					VertexBufferData.push_back(innerRing[i]);
					VertexBufferData.push_back(outerRing[next]);

					VertexBufferData.push_back(outerRing[next]);
					VertexBufferData.push_back(innerRing[i]);
					VertexBufferData.push_back(innerRing[next]);
				}
			}
		}

		else {
			float left = Center[0] - HalfWidth;
			float right = Center[0] + HalfWidth;
			float top = Center[1] - HalfHeight;
			float bottom = Center[1] + HalfHeight;

			if (Width == 0 || Width >= std::max(HalfWidth, HalfHeight)) {
				VertexBufferData = {
					{left, top}, {right, top}, {left, bottom},
					{right, top}, {right, bottom}, {left, bottom}
				};
			}
			else {
				float inner_left = left + Width;
				float inner_right = right - Width;
				float inner_top = top + Width;
				float inner_bottom = bottom - Width;

				// Top
				VertexBufferData.insert(VertexBufferData.end(), {
					{left, top}, {inner_left, inner_top}, {right, top},
					{right, top}, {inner_left, inner_top}, {inner_right, inner_top}
					});

				// Right
				VertexBufferData.insert(VertexBufferData.end(), {
					{right, top}, {inner_right, inner_top}, {right, bottom},
					{right, bottom}, {inner_right, inner_top}, {inner_right, inner_bottom}
					});

				// Bottom
				VertexBufferData.insert(VertexBufferData.end(), {
					{right, bottom}, {inner_right, inner_bottom}, {left, bottom},
					{left, bottom}, {inner_right, inner_bottom}, {inner_left, inner_bottom}
					});

				// Left
				VertexBufferData.insert(VertexBufferData.end(), {
					{left, bottom}, {inner_left, inner_bottom}, {left, top},
					{left, top}, {inner_left, inner_bottom}, {inner_left, inner_top}
					});
			}
		}

		glBindVertexArray(vao);
		glBindBuffer(GL_ARRAY_BUFFER, vbo);
		glBufferData(GL_ARRAY_BUFFER,
			VertexBufferData.size() * sizeof(Vertex),
			VertexBufferData.data(),
			GL_STATIC_DRAW);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE,
			sizeof(Vertex), (void*)0);

		VertexBufferSize = VertexBufferData.size();
	}

	Registry::GenericShaderInstance->Use();

	glUniform4fv(glGetUniformLocation(Registry::GenericShaderInstance->Get(),
		"FillColor"),
		1, Color);

	bool DoBlend = Color[3] != 1.0f;

	if (DoBlend) {
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glEnable(GL_BLEND);
	}

	glBindVertexArray(vao);
	glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(VertexBufferSize));

	if (DoBlend) {
		glDisable(GL_BLEND);
	}
}