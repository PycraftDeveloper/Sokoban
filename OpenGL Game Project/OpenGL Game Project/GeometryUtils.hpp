#pragma once

struct Vertex {
	float x, y;
};

struct TexCoordVertex : public Vertex {
	float u, v;
};