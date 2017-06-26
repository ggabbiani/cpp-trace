/***************************************************************************
                          trace.h  -  description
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

#ifndef TRACE_H
#define TRACE_H

#include <iostream>
#include <sstream>

namespace debug {

/** Simple trace facility class. Based on constructor/destructor C++ concept,
  * the Trace objects allow easy indentation of tracing messages.
  * @author Giampiero Gabbiani
  */
class Trace {
template <class T>
friend Trace& operator << (Trace&,const T&);
template <class T>
friend Trace& operator << (Trace&,T&&);
public:
  /**
   * default constructor.
   * @param name the name of the trace object
   */
  explicit Trace(const std::string& name);
  /**
   * default constructor.
   * @param name the name of the trace object
   */
  explicit Trace(const char* name);
  /**
   * destructor.
   */
  ~Trace();
  /**
   * when true, time stamp is enqueued to the trace output.
   */
  static bool ts;
  /**
   * when true, pid is prefixed to every trace output.
   */
  static bool pid;
  /**
   * trace output stream.
   */
  static std::ostream* out;
public:
  /** trace applicator */
  Trace& operator << (Trace& (*pf)(Trace&)) { return pf(*this); }
  /** flush buffer to the current output stream.*/
  void flush();
  /**
   * enqueue a flush request on the current trace message.
   */
  static Trace& end(Trace& trace);
private:
  /** output stream buffer */
  std::stringstream buffer;
  /** prepare the message header in the buffer according to the attribute state */
  void initBuffer();
  /** global indentation counter */
  static int indent;
  /** the name of the trace */
  const std::string name;
  /** @return current time stamp string */
  std::string timeStamp();
};

/**
  * enqueue a value on the current trace message.
  */
template <class T>
Trace& operator << (Trace& tracer,const T& value) {
  tracer.initBuffer();
  tracer.buffer<<value;
  return tracer;
}

template <class T>
Trace& operator << (Trace& tracer,T&& value) {
  tracer.initBuffer();
  tracer.buffer<<value;
  return tracer;
}

}

#ifdef DOTRACE
  /** new trace object function named */
  #define TR_FUNC debug::Trace __trace__(__PRETTY_FUNCTION__)
  /** a new trace named by parameter
   * @param name the name of the trace object
   */
  #define TR_NEW(name) debug::Trace __trace__(name)
  /** enqueue a message to the current trace object
   * @param p the message constituited by one or more parameters concatenated through the << operator
   */
  #define TR_MSG(p) __trace__<<p<<debug::Trace::end
  /** trace object signaling a NOT IMPLEMENTED function */
  #define TR_NOIMP debug::Trace __trace__(std::string(__PRETTY_FUNCTION__)+" NOT IMPLEMENTED YET")
#else
  #define TR_FUNC
  #define TR_NEW(name)
  #define TR_MSG(p)
  #define TR_NOIMP
#endif

#endif
