#include "GLErrStream.h"

#include <iostream>

#ifdef MAC_OSX
#include<OpenGL/gl3.h>
#else
#include<GL/glew.h>
#include<GL/gl.h>

#endif

void GLPrintErr(const char* name, const char* file, const int line)
{
    GLPrintErr(name,file,line,[](const char* n,const char* f,const int ln,const char* msg)
                                {std::cerr<<"GLError["<<f<<':'<<ln<<"]: "<<n<<": "<<msg<<std::endl;});
}


void GLPrintErr(const char* name, const char* file, const int line, ReportFn printFn)
{
    unsigned int err=glGetError();
    const char* outStr;
    int print=1;
    switch(err)
    {
        case GL_INVALID_ENUM:
            outStr="Invalid Enumerated Argument";
            break;
        case GL_INVALID_VALUE:
            outStr="Invalid Value";
            break;
        case GL_INVALID_OPERATION:
            outStr="Operation Not Allowed";
            break;
        case GL_STACK_OVERFLOW:
            outStr="Stack Overflow";
            break;
        case GL_OUT_OF_MEMORY:
            outStr="Out of Memory";
            break;
  /*      case GL_TABLE_TOO_LARGE:
            outStr="Table Exceeds Maximum Size";
            break;
  */    case GL_NO_ERROR:
            print=0;
        break;
        default:
            print=0;
            outStr="No Error";
    };

    if(print)
        printFn(name,file,line,outStr);
        //printf("GLError[%s,%i]: %s: %s",file,line,name,outStr);
}
