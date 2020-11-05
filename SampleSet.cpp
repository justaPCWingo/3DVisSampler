#include "SampleSet.h"
#include <limits>
#include <iostream>
#include <algorithm>

const float SampleSet::TEMPMIN=0.;
const float SampleSet::TEMPMAX=170.;

SampleSet::SampleSet(const float valMin, const float valMax)
    :_valMin(valMin)
    ,_valMax(valMax)
    ,_cubeDim(32)
{

}

SampleSet::SampleSet(const float valMin, const float valMax,std::initializer_list<glm::vec4> ilst)
    :SampleSet(valMin,valMax)
{
    for(const glm::vec4 & v : ilst)
    {
        _centers.push_back(v);
    }
}

SampleSet::SampleSet(std::istream &inData)
    :SampleSet(0.,0.)
{
    float x,y,z,t;

    inData>>_valMin;
    inData>>_valMax;

    while(inData.good())
    {
        inData>>x>>y>>z>>t;
        _centers.push_back(glm::vec4(x,y,z,t));
    }
}

void SampleSet::Add(const glm::vec3 &position, const float &temperature)
{
    _centers.emplace_back(glm::vec4(position,temperature));
}

float *SampleSet::GenerateData(const bool normalize)
{
    return GenerateData(glm::ivec2(0,_cubeDim),glm::ivec2(0,_cubeDim),glm::ivec2(0,_cubeDim),normalize);
}

float *SampleSet::GenerateData(const glm::ivec2 &xRange, const glm::ivec2 &yRange, const glm::ivec2 &zRange, const bool normalize)
{
    //four points of 3 floats for each quad
    const unsigned int buffSize=static_cast<unsigned int>((xRange[1]-xRange[0])*(zRange[1]-zRange[0])*(zRange[1]-zRange[0]));

    float* dataBuff=new float[buffSize];

    const float INC_STEP = GetStepIncrement();

    glm::ivec3 diffs((xRange[1]-xRange[0]),(zRange[1]-zRange[0]),(zRange[1]-zRange[0]));
    //initialize buffers
    float xCoord, yCoord,zCoord;
    float maxTemp=0.;
    int currInd;
    float vMin = std::numeric_limits<float>::max();
    float vMax = std::numeric_limits<float>::min();
    //construct data volume
    for(int x=xRange[0]; x < xRange[1]; x++)
    {
        xCoord=(x*INC_STEP) - 1.f;
        for(int y=yRange[0]; y< yRange[1]; y++)
        {
            yCoord=(y*INC_STEP) - 1.f;

            for(int z=zRange[0]; z< zRange[1]; z++)
            {
                zCoord=(z*INC_STEP) - 1.f;

                currInd=(((x-xRange[0])*diffs.y*diffs.z) + ((y-yRange[0])*diffs.z)+(z-zRange[0]));
                //std::cout<<"( "<<x-xRange[0]<<", "<<y-yRange[0]<<", "<<z-zRange[0]<<" ): "<<currInd<<std::endl;

                //add quad to xy
                dataBuff[currInd]=Temperature(xCoord,yCoord,zCoord);

                vMin = std::min(vMin,dataBuff[currInd]);
                vMax = std::max(vMax,dataBuff[currInd]);

                if(dataBuff[currInd]>maxTemp)
                    maxTemp=dataBuff[currInd];
                //printf("%i (%.2f,%.2f,%.2f)\n",currInd,dataBuff[currInd],dataBuff[currInd+1],dataBuff[currInd+2]);

                //if(xCoord>.85 && yCoord<-.85 && zCoord<-.85)
                //std::cout<<currInd<<": ("<<xCoord<<", "<<yCoord<<", "<<zCoord<<" ): "<<dataBuff[currInd]<<std::endl;
            }
        }
    }

    if(normalize)
    {
        float vRange = vMax-vMin;
        for (unsigned int i=0; i<buffSize; ++i)
            dataBuff[i] = (dataBuff[i]-vMin)/vRange;
    }
    return dataBuff;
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


float SampleSet::Temperature( const float x, const float y, const float z )
{
    float t = 0.0;

    for( auto center: _centers)
    {
        float dx = x - center.x;
        float dy = y - center.y;
        float dz = z - center.z;
        float rsqd = pow(dx,2) + pow(dy,2) + pow(dz,2);
        t += center.a * exp( -5.f*rsqd );
    }

    if( t > _valMax )
        t = _valMax;

    return t;
}

Octifier::Octifier(SampleSet *sampler, glm::ivec3 centerInd, const bool normalize)
    :_sampler(sampler)
    ,_normalize(normalize)
    ,_nextInd(0)
{
    using namespace glm;

    unsigned int maxInd = sampler->GetCubeDim();
    _ranges[0]={ ivec2(0,centerInd.x),      ivec2(0,centerInd.y),      ivec2(0,centerInd.z)      };
    _ranges[1]={ ivec2(centerInd.x,maxInd), ivec2(0,centerInd.y),      ivec2(0,centerInd.z)      };
    _ranges[2]={ ivec2(0,centerInd.x),      ivec2(centerInd.y,maxInd), ivec2(0,centerInd.z)      };
    _ranges[3]={ ivec2(centerInd.x,maxInd), ivec2(centerInd.y,maxInd), ivec2(0,centerInd.z)      };
    _ranges[4]={ ivec2(0,centerInd.x),      ivec2(0,centerInd.y),      ivec2(centerInd.z,maxInd) };
    _ranges[5]={ ivec2(centerInd.x,maxInd), ivec2(0,centerInd.y),      ivec2(centerInd.z,maxInd) };
    _ranges[6]={ ivec2(0,centerInd.x),      ivec2(centerInd.y,maxInd), ivec2(centerInd.z,maxInd) };
    _ranges[7]={ ivec2(centerInd.x,maxInd), ivec2(centerInd.y,maxInd), ivec2(centerInd.z,maxInd) };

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
