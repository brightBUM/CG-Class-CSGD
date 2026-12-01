#include<vector>
#include<glad/glad.h>
#include<iostream>
#pragma once

struct Attribute
{
	int size;
	int offset;
};

class Mesh
{
	std::vector<float> vertices;
	std::vector<unsigned int> indices;

	unsigned int VBO, EBO, VAO;

public:
	Mesh(const std::vector<float> &v,const std::vector<unsigned int> &i);
	void CreateBuffers();
	void LinkAttributes(std::vector<Attribute>);
	void Render();
};

