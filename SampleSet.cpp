#include "SampleSet.h"
#include <limits>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <limits>

SampleSet::SampleSet(const float valMin, const float valMax)
    :_valMin(valMin)
    ,_valMax(valMax)
    ,_cubeDim(32)
{

}


float *SampleSet::GenerateData(const bool normalize)
{
    return GenerateData(glm::ivec2(0,_cubeDim),glm::ivec2(0,_cubeDim),glm::ivec2(0,_cubeDim),normalize);
}

void SampleSet::SetCubeDim(const unsigned int &cubeDim)
{
    _cubeDim = cubeDim;
}

unsigned int SampleSet::GetCubeDim() const
{
    return _cubeDim;
}

glm::vec2 SampleSet::GetValueRange() const
{
//    float minval = std::numeric_limits<float>::max();
//    float maxval = std::numeric_limits<float>::min();

//    for (auto & center: _centers)
//    {
//        minval = std::min(minval,center.a);
//        maxval = std::max(maxval,center.a);
//    }

//    return glm::vec2(minval,maxval);
    return glm::vec2(_valMin,_valMax);
}

float SampleSet::GetStepIncrement() const
{
    return 2.0f/(_cubeDim-1);
}


Octifier::Octifier(SampleSet *sampler, glm::ivec3 centerInd, const bool normalize)
    :_sampler(sampler)
    ,_normalize(normalize)
    ,_nextInd(0)
{
    using namespace glm;

    unsigned int maxInd = sampler->GetCubeDim();
    _ranges[0]={ {0,          centerInd.x}, {0,          centerInd.y}, {0,          centerInd.z} };
    _ranges[1]={ {0,          centerInd.x}, {0,          centerInd.y}, {centerInd.z,maxInd     } };
    _ranges[2]={ {0,          centerInd.x}, {centerInd.y,maxInd},      {0,          centerInd.z} };
    _ranges[3]={ {0,          centerInd.x}, {centerInd.y,maxInd},      {centerInd.z,maxInd     } };
    _ranges[4]={ {centerInd.x,maxInd},      {0,          centerInd.y}, {0,          centerInd.z} };
    _ranges[5]={ {centerInd.x,maxInd},      {0,          centerInd.y}, {centerInd.z,maxInd     } };
    _ranges[6]={ {centerInd.x,maxInd},      {centerInd.y,maxInd},      {0,          centerInd.z} };
    _ranges[7]={ {centerInd.x,maxInd},      {centerInd.y,maxInd},      {centerInd.z,maxInd     } };

}

float *Octifier::operator()(glm::ivec3 *counts)
{
    if (_nextInd >=8)
        return nullptr;

    SubRange & xyzRange=_ranges[_nextInd++];

//    if (center)
//    {
//        center->x = (xyzRange.xRange[0]+xyzRange.xRange[1])/2;
//        center->y = (xyzRange.yRange[0]+xyzRange.yRange[1])/2;
//        center->z = (xyzRange.zRange[0]+xyzRange.zRange[1])/2;
//    }

    if (counts)
    {
        counts->x = xyzRange.xRange[1]-xyzRange.xRange[0];
        counts->y = xyzRange.yRange[1]-xyzRange.yRange[0];
        counts->z = xyzRange.zRange[1]-xyzRange.zRange[0];
    }
    return _sampler->GenerateData(xyzRange.xRange,xyzRange.yRange,xyzRange.zRange,_normalize);
}

glm::ivec3 Octifier::maxBuffSize() const
{
    glm::ivec3 maxes(-std::numeric_limits<float>::infinity());

    for (int i=0;i<8;++i)
    {
        const SubRange &rng = _ranges[i];
        for(int j=0;j<3;++j)
        {
            maxes[j]=std::max(maxes[j],rng[j][1]-rng[j][0]);
        }
    }
    return maxes;
}

const glm::ivec2 &Octifier::SubRange::operator[](int i) const
{
    switch(i)
    {
        case 0:
            return xRange;
        case 1:
            return yRange;
        case 2:
            return zRange;
    }

    throw std::exception();
}
