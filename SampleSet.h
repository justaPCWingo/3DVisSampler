#pragma once
#include <vector>
#include <initializer_list>
#include <glm/glm.hpp>

class SampleSet
{
public:
    SampleSet();
    SampleSet(std::initializer_list<glm::vec4> ilst);

    void Add(const glm::vec3 & position, const float & temperature);

    float* GenerateData(const bool normalize = false);

    void SetCubeDim(const unsigned int & cubeDim);
    unsigned int GetCubeDim() const;

    glm::vec2 GetValueRange() const;

    float GetStepIncrement() const;

    static const float TEMPMIN;
    static const float TEMPMAX;

private:
    std::vector<glm::vec4> _centers;
    unsigned int _cubeDim;

    float Temperature( const float x, const float y, const float z );
};

