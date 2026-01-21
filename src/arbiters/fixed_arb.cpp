#include "fixed_arb.hpp"
#include <iostream>
#include <limits>

using namespace std ;

FixedArbiter::FixedArbiter( Module *parent, const string &name, int size ) 
  : Arbiter( parent, name, size ) {
}

void FixedArbiter::PrintState() const  {
}

void FixedArbiter::UpdateState() {
  // Fixed priority arbiter does not update state
}

void FixedArbiter::AddRequest( int input, int id, int pri )
{
  // If this is the first request, or has higher priority, 
  // or same priority but lower input index (fixed priority rule), select it.
  if(!_request[input].valid || (_request[input].pri < pri)) {
    if((_num_reqs == 0) || 
       (pri > _highest_pri) || 
       ((pri == _highest_pri) && (input < _best_input))) {
      _highest_pri = pri;
      _best_input = input;
    }
  }
  Arbiter::AddRequest(input, id, pri);
}

int FixedArbiter::Arbitrate( int* id, int* pri ) {
  _selected = _best_input;
  return Arbiter::Arbitrate(id, pri);
}

void FixedArbiter::Clear()
{
  _highest_pri = numeric_limits<int>::min();
  _best_input = -1;
  Arbiter::Clear();
}