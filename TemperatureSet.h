#pragma once

#include "SampleSet.h"

class TemperatureSet : public SampleSet
{
public:
    TemperatureSet(const float valMin, const float valMax);
    TemperatureSet(const float valMin, const float valMax,std::initializer_list<glm::vec4> ilst);
    TemperatureSet(std::istream & inData);

    void Add(const glm::vec3 & position, const float & temperature);

    float* GenerateData(const glm::ivec2 &xRange, const glm::ivec2 &yRange, const glm::ivec2 &zRange, const bool normalize = false) override;

    static const float TEMPMIN;
    static const float TEMPMAX;

private:
    std::vector<glm::vec4> _centers;
    float Temperature( const float x, const float y, const float z );

};

