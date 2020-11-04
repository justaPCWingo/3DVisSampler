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
    //four points of 3 floats for each quad
    const unsigned int buffSize=static_cast<unsigned int>(std::pow(_cubeDim,3));

    float* dataBuff=new float[buffSize];

    const float INC_STEP = GetStepIncrement();

    //initialize buffers
    float xCoord, yCoord,zCoord;
    float maxTemp=0.;
    int currInd;
    float vMin = std::numeric_limits<float>::max();
    float vMax = std::numeric_limits<float>::min();
    //construct data volume
    for(unsigned int x=0; x < _cubeDim; x++)
    {
        xCoord=(x*INC_STEP) - 1.f;
        for(unsigned int y=0; y< _cubeDim; y++)
        {
            yCoord=(y*INC_STEP) - 1.f;

            for(unsigned int z=0; z< _cubeDim; z++)
            {
                zCoord=(z*INC_STEP) - 1.f;

                currInd=((x*_cubeDim*_cubeDim) + (y*_cubeDim)+z);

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
