#pragma once
#include "SampleSet.h"

class TestSet : public SampleSet
{
public:
    TestSet(const float valMin, const float valMax);

    // SampleSet interface
public:
    float *GenerateData(const glm::ivec2 &xRange, const glm::ivec2 &yRange, const glm::ivec2 &zRange, const bool normalize) override;
};
