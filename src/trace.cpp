/***************************************************************************
                          trace.cpp  -  description
                             -------------------
    begin                : Wed Aug 15 2001
    copyright            : (C) 2001,2014 by Giampiero Gabbiani
    email                : giampiero@gabbiani.org
 ***************************************************************************/

/***************************************************************************
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/
#include <iomanip>
#include <sstream>
#include <time.h>
#include <unistd.h>

#include "debug/trace.h"

using namespace std;

namespace debug {

bool Trace::ts = true;
bool Trace::pid = true;
ostream* Trace::out = &cout;

Trace::Trace(const char* m) : name(m) {
  initBuffer();
  buffer<<"+ "<<name;
  flush();
  indent += 2;
}
Trace::Trace(const string& m) : name(m) {
  initBuffer();
  buffer<<"+ "<<name;
  flush();
  indent += 2;
}
Trace::~Trace() {
  indent -= 2;
  initBuffer();
  buffer<<"- "<<name;
  flush();
}
string Trace::timeStamp() {
  const time_t t = time(NULL);
  string s(ctime(&t));
  return s.substr(0,s.length()-1);
}
void Trace::flush() {
  if (buffer) {
    *out<<buffer.str()<<std::endl;
    buffer.str("");
  }
}

Trace& Trace::end(Trace& trace) {
  if (trace.buffer) {
    *trace.out<<trace.buffer.str()<<std::endl;
    trace.buffer.str("");
  }
  return trace;
}
void Trace::initBuffer() {
  if (buffer.str().empty()) {
    if (ts)
      buffer<<timeStamp()<<':';
    if (pid)
      buffer<<setw(8)<<hex<<getpid()<<dec;
//      buffer<<':'<<setw(8)<<hex<<getpid()<<dec<<setw(indent)<<""<<setw(0);
    buffer<<setw(indent)<<""<<setw(0);
  }
}
int Trace::indent = 0;

}
