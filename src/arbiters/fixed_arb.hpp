#ifndef _FIXED_ARB_HPP_
#define _FIXED_ARB_HPP_

#include "arbiter.hpp"

class FixedArbiter : public Arbiter {

public:
  // Constructors
  FixedArbiter( Module *parent, const string &name, int size ) ;

  // Print priority matrix to standard output
  virtual void PrintState() const ;
  
  // Update priority matrix based on last aribtration result
  virtual void UpdateState() ; 

  // Arbitrate amongst requests. Returns winning input and 
  // updates pointers to metadata when valid pointers are passed
  virtual int Arbitrate( int* id = 0, int* pri = 0) ;

  virtual void AddRequest( int input, int id, int pri ) ;

  virtual void Clear();

} ;

#endif