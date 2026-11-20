#ifndef _SNEK_FLOW_HH
#define _SNEK_FLOW_HH


#include <vector>
#include <utility>
#include <string>
#include <memory>
#include <map>
#include "snek-check.hh"

class Node;

typedef std::shared_ptr<Node> Node_ptr;
typedef std::vector<Node_ptr> Node_vec;
typedef std::map<std::string, Node_ptr> Node_map;

class Flow {
  Node_ptr head;
  Inst_vec vec;
  Flow(Inst_vec vec);
};

class Node{
  int start;
  int end;
  Node_vec parents;
  Node_vec children;
  std::string label;
  Node(int s, int e) : start{s}, end{e} {};
  Inst_ptr getEnd(Inst_vec vec);
};

#endif
