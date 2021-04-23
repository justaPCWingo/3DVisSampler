#include "TestSet.h"


TestSet::TestSet(const float valMin, const float valMax)
    :SampleSet(valMin,valMax)
{}


float *TestSet::GenerateData(const glm::ivec2 &xRange, const glm::ivec2 &yRange, const glm::ivec2 &zRange, const bool normalize)
{
    const unsigned int buffSize=static_cast<unsigned int>((xRange[1]-xRange[0])*(yRange[1]-yRange[0])*(zRange[1]-zRange[0]));

    float* dataBuff=new float[buffSize];
    glm::ivec3 diffs((xRange[1]-xRange[0]),(yRange[1]-yRange[0]),(zRange[1]-zRange[0]));
    int currInd;

    for(int x=xRange[0]; x < xRange[1]; x++)
    {
        for(int y=yRange[0]; y< yRange[1]; y++)
        {
            for(int z=zRange[0]; z< zRange[1]; z++)
            {
                currInd=(((x-xRange[0])*diffs.y*diffs.z) + ((y-yRange[0])*diffs.z)+(z-zRange[0]));
                dataBuff[currInd]=z+(100*y)+(10000*x);
            }
        }
    }
    return dataBuff;
}
