#include <iostream>
#include <iomanip>
#include "TestSet.h"

int main()
{
    TestSet ts(0,100000);
    ts.SetCubeDim(2);
    float* buff = ts.GenerateData({0,2},{0,2},{0,2},false);

    for (int i=0;i<8;++i)
        std::cout<<std::setfill(' ')<<std::setw(7)<<buff[i]<<std::endl;
    delete[] buff;

    std::cout<<"======="<<std::endl;
    Octifier oct(&ts,{1,1,1});
    float* oBuff;
    while((oBuff=oct()))
    {
        std::cout<<std::setfill(' ')<<std::setw(7)<<oBuff[0]<<std::endl;
        delete[] oBuff;
    }
    return 0;
}

