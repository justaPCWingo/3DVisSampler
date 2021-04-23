#include "TemperatureSet.h"

const float TemperatureSet::TEMPMIN=0.;
const float TemperatureSet::TEMPMAX=170.;

TemperatureSet::TemperatureSet(const float valMin, const float valMax)
:SampleSet(valMin,valMax)
{}

TemperatureSet::TemperatureSet(const float valMin, const float valMax,std::initializer_list<glm::vec4> ilst)
:SampleSet(valMin,valMax)
{
    for(const glm::vec4 & v : ilst)
    {
        _centers.push_back(v);
    }
}

TemperatureSet::TemperatureSet(std::istream & inData)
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

void TemperatureSet::Add(const glm::vec3 &position, const float &temperature)
{
    _centers.emplace_back(glm::vec4(position,temperature));
}

float *TemperatureSet::GenerateData(const glm::ivec2 &xRange, const glm::ivec2 &yRange, const glm::ivec2 &zRange, const bool normalize)
{
    //four points of 3 floats for each quad
    const unsigned int buffSize=static_cast<unsigned int>((xRange[1]-xRange[0])*(yRange[1]-yRange[0])*(zRange[1]-zRange[0]));

    float* dataBuff=new float[buffSize];

    const float INC_STEP = GetStepIncrement();

    glm::ivec3 diffs((xRange[1]-xRange[0]),(yRange[1]-yRange[0]),(zRange[1]-zRange[0]));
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


float TemperatureSet::Temperature( const float x, const float y, const float z )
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
