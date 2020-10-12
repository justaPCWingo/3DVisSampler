/*
 *  GLErrStream.h
 *  VBO TEST
 *
 *  Created by Patrick  Wingo on 3/8/11.
 *  Copyright 2011 __MyCompanyName__. All rights reserved.
 *
 */
#pragma once

using ReportFn = void(*)(const char*,const char*,const int, const char*);
void GLPrintErr(const char* name, const char* file, const int line);
void GLPrintErr(const char* name, const char* file, const int line,ReportFn printFn);

#if defined(DEBUG) || defined(_DEBUG) || defined(ASSERT_GL_ERR)
    #define ASSERT_GL( x ) GLPrintErr( x, __FILE__,__LINE__)
#else
#define ASSERT_GL( x )
#endif

