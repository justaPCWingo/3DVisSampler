#pragma once
#include <vector>
#include <iostream>
#include <initializer_list>
#include <glm/glm.hpp>

class SampleSet
{
public:
    SampleSet(const float valMin, const float valMax);
    SampleSet(const float valMin, const float valMax,std::initializer_list<glm::vec4> ilst);
    SampleSet(std::istream & inData);

    void Add(const glm::vec3 & position, const float & temperature);

    float* GenerateData(const bool normalize = false);
    float* GenerateData(const glm::ivec2 &xRange, const glm::ivec2 &yRange, const glm::ivec2 &zRange, const bool normalize = false);

    void SetCubeDim(const unsigned int & cubeDim);
    unsigned int GetCubeDim() const;

    glm::vec2 GetValueRange() const;

    float GetStepIncrement() const;

    static const float TEMPMIN;
    static const float TEMPMAX;

private:
    float _valMin;
    float _valMax;
    std::vector<glm::vec4> _centers;
    unsigned int _cubeDim;

    float Temperature( const float x, const float y, const float z );
};

class Octifier
{
public:
    Octifier(SampleSet* sampler,glm::ivec3 centerInd,const bool normalize=false);

    float *operator()(glm::ivec3* counts = nullptr);

private:

    struct SubRange
    {
        glm::vec2 xRange;
        glm::vec2 yRange;
        glm::vec2 zRange;
    };

    SampleSet* _sampler;
    bool _normalize;

    SubRange _ranges[8];
    unsigned int _nextInd;
};
