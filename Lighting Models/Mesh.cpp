#include "Mesh.h"

Mesh::Mesh(const std::vector<float>& v, const std::vector<unsigned int>& i)
{
    this->vertices = v;
    this->indices = i;

    CreateBuffers();
}

void Mesh::CreateBuffers()
{
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size()*sizeof(float), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
}

void Mesh::LinkAttributes(std::vector<Attribute> attributes)
{
    int vertexSize=0;

    for (int i = 0; i < attributes.size(); i++)
    {
        vertexSize += attributes[i].size;
    }

    for(int i=0; i< attributes.size(); i++)
    {
        glVertexAttribPointer(i, attributes[i].size, GL_FLOAT, GL_FALSE, 
            vertexSize * sizeof(float), 
            (void*)(attributes[i].offset * sizeof(float)));
        glEnableVertexAttribArray(i);
    }

    glBindVertexArray(0);
    
}

void Mesh::Render()
{
	glBindVertexArray(VAO);
	glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
}
