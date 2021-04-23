#include "Context.h"

std::ostream & operator<<(std::ostream & out, glm::mat4 & inMat)
{
    for (int i = 0; i<4;++i)
    {
        if (i==0)
            out<<u8"⌈";
        else if (i==3)
            out<<u8"⌊";
        else
            out<<u8"⎢";
        for (int j = 0; j<4;++j)
            out<<std::setfill(' ')<<std::setw(8)<<std::setprecision(4)<<inMat[j][i];
        if (i==0)
            out<<u8" ⌉";
        else if (i==3)
            out<<u8" ⌋";
        else
            out<<u8" ⎮";

        out<<std::endl;
    }
    return out;
}

std::ostream & operator<<(std::ostream & out, glm::vec4 & inMat)
{
    out<<u8"〈";
    for (int j = 0; j<4;++j)
        out<<std::setfill(' ')<<std::setw(8)<<std::setprecision(4)<<inMat[j];
    out<<u8" 〉"<<std::endl;
    return out;
}


std::ostream & operator<<(std::ostream & out, glm::vec3 & inMat)
{
    out<<u8"〈";
    for (int j = 0; j<3;++j)
        out<<std::setfill(' ')<<std::setw(8)<<std::setprecision(4)<<inMat[j];
    out<<u8" 〉"<<std::endl;
    return out;
}
