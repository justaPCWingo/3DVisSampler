#pragma once
#include <vector>
#include <iostream>
#include <initializer_list>
#include <glm/glm.hpp>

class SampleSet
{
public:
    SampleSet(const float valMin, const float valMax);

    float* GenerateData(const bool normalize = false);
    virtual float* GenerateData(const glm::ivec2 &xRange, const glm::ivec2 &yRange, const glm::ivec2 &zRange, const bool normalize = false)=0;

    void SetCubeDim(const unsigned int & cubeDim);
    unsigned int GetCubeDim() const;

    glm::vec2 GetValueRange() const;

    float GetStepIncrement() const;

protected:
    float _valMin;
    float _valMax;
    unsigned int _cubeDim;

};

class Octifier
{
public:
    Octifier(SampleSet* sampler,glm::ivec3 centerInd,const bool normalize=false);

    float *operator()(glm::ivec3* counts = nullptr);

    glm::ivec3 maxBuffSize() const;
private:

    struct SubRange
    {
        glm::ivec2 xRange;
        glm::ivec2 yRange;
        glm::ivec2 zRange;

        const glm::ivec2 &operator [](int i) const;

    };

    SampleSet* _sampler;
    bool _normalize;

    SubRange _ranges[8];
    unsigned int _nextInd;
};
