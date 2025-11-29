#include <fstream>
#include <iostream>
#include <vector>

std::ifstream in;
std::string inName;

std::vector<float> vertices;
std::vector<float> vertexNormals;
std::vector<float> normals;
std::vector<unsigned short> indices;

void
NormalizeInName()
{
    for (auto& c : inName)
    {
        if (c == '.')
        {
            c = '_';
        }
    }
}

void
ParseVertex()
{
    float f;
    for (int i = 0; i < 3; i++)
    {
        in >> f;
        vertices.push_back(f);
    }
}

void
ParseNormal()
{
    float f;
    for (int i = 0; i < 3; i++)
    {
        in >> f;
        vertexNormals.push_back(f);
    }
}

void
ParseFace()
{
    normals.resize(vertices.size());

    unsigned short s;
    unsigned short n;
    for (int i = 0; i < 3; i++)
    {
        in >> s;
        s -= 1;
        indices.push_back(s);

        in.ignore(2);

        in >> n;
        n -= 1;
        for (int j = 0; j < 3; j++)
        {
            normals[s * 3 + j] = vertexNormals[n * 3 + j];
        }
    }
}

void
Print()
{
    std::cout << "#pragma once" << std::endl;
    std::cout << "struct " << inName << " {" << std::endl;

    std::cout << "inline static const GLsizei vertices_size = "
              << vertices.size() << ';' << std::endl;
    std::cout << "inline static GLfloat vertices[] = {" << std::endl;
    for (size_t i = 0; i < vertices.size(); i++)
    {
        std::cout << vertices[i] << ',';
        if ((i % 3) == 2)
        {
            std::cout << std::endl;
        }
    }
    std::cout << "};" << std::endl;

    std::cout << "inline static const GLsizei normals_size = " << normals.size()
              << ';' << std::endl;
    std::cout << "inline static GLfloat normals[] = {" << std::endl;
    for (size_t i = 0; i < normals.size(); i++)
    {
        std::cout << normals[i] << ',';
        if ((i % 3) == 2)
        {
            std::cout << std::endl;
        }
    }
    std::cout << "};" << std::endl;

    std::cout << "inline static const GLsizei indices_size = " << indices.size()
              << ';' << std::endl;
    std::cout << "inline static GLushort indices[] = {" << std::endl;
    for (size_t i = 0; i < indices.size(); i++)
    {
        std::cout << indices[i] << ',';
        if ((i % 3) == 2)
        {
            std::cout << std::endl;
        }
    }
    std::cout << "};" << std::endl;

    std::cout << "};" << std::endl;
}

int
main(int argc, char* argv[])
{
    if (argc < 2)
    {
        return 0;
    }

    inName = argv[1];
    in.open(inName, std::ios::in);
    if (!in.is_open())
    {
        std::cerr << "File not found!" << std::endl;
    }
    NormalizeInName();

    while (!in.eof() && !in.bad())
    {
        switch(in.get())
        {
            case 'v':
            {
                if (in.get() == 'n')
                    ParseNormal();
                else
                     ParseVertex();

                break;
            }
            case 'f': ParseFace(); break;
            default: ;
        }

        in.ignore(10000, '\n');
    }

    Print();
}
