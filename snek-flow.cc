#include <variant>
#include <string>
#include "snek-ast.hh"
#include "snek-check.hh"
#include "snek-inst.hh"
#include "snek-flow.hh"

Flow::Flow(Inst_vec vec){
    vec = vec;

    std::shared_ptr<Node_map> nodeMap = std::shared_ptr<Node_map>(new Node_map());
    head = nodeFromLoc(findLabel("main"), *nodeMap);
    createGraph(*nodeMap, nullptr, head);
}

void Flow::createGraph(Node_map nodeMap, Node_ptr returnNode, Node_ptr currentNode){
    std::string label;
    Node_ptr nextNode;
    std::shared_ptr<Node_map> functionMap; //might be bad? idk

    switch(currentNode->getEnd(vec)->getType()){
      case Cll:
        
        //create node following CLL (the return location)
        nextNode = nodeFromLoc((currentNode->end)+1, nodeMap);
        
        //create graph for the function call
        label = std::dynamic_pointer_cast<CLL>(currentNode->getEnd(vec))->lbl;
        functionMap = std::shared_ptr<Node_map>(new Node_map());
        createChild(label, *functionMap, currentNode, nextNode);

       break;

      case Jmp:
        label = std::dynamic_pointer_cast<JMP>(currentNode->getEnd(vec))->lbl;
        createChild(label, nodeMap, currentNode, returnNode);
        
        break;

      case Bra:
        
        //create true child
        label = std::dynamic_pointer_cast<BRA>(currentNode->getEnd(vec))->lblt;
        createChild(label, nodeMap, currentNode, returnNode);
        //create false child
        label = std::dynamic_pointer_cast<BRA>(currentNode->getEnd(vec))->lblf;
        createChild(label, nodeMap, currentNode, returnNode);
        break;

      case Brz:
        label = std::dynamic_pointer_cast<BRZ>(currentNode->getEnd(vec))->lblt;
        createChild( label, nodeMap, currentNode, returnNode);
        label = std::dynamic_pointer_cast<BRZ>(currentNode->getEnd(vec))->lblf;
        createChild( label, nodeMap, currentNode, returnNode);
        break;

      case Rtn:
        currentNode->children.push_back(returnNode);
        if(returnNode){
          returnNode->parents.push_back(currentNode);
        } 
        break;

      case Other:
        nextNode = nodeFromLoc(currentNode->end+1, nodeMap);
        currentNode->children.push_back(nextNode);
        nextNode->parents.push_back(currentNode);
        createGraph( nodeMap, returnNode, nextNode);
      break;

      default:
        throw std::runtime_error("somehow got a node to end on something weird");
    }

}

Node_ptr Flow::createChild(std::string label, Node_map &nodeMap, Node_ptr currentNode, Node_ptr returnNode){
      Node_ptr child = nodeFromLoc(findLabel(label), nodeMap);
      child->parents.push_back(currentNode);  
      currentNode->children.push_back(child);
      createGraph( nodeMap, returnNode, child);
      return child;
}

Node_ptr Flow::nodeFromLoc(int loc, Node_map &map){
    
    int i = loc;//start this at loc so that if our block is a single line containing a control flow instruction we check the first line

    //if this is a LBL, check for it in the map
    std::string label = "";
    if (vec[loc]->getType() == Lbl){

      label = std::dynamic_pointer_cast<LBL>(vec[loc])->lbl;
      if(map.count(label)){
          return map[label];
      }

      i++; //prevent us from producing one-line blocks for labels
    }

    //set i to the index of the next control flow instruction
    while(vec[i]->getType() != Other && i < vec.size()){
        i++;
    }

    //if we end on a label, the block should end on the instruction preceding the label
    if(vec[i]->getType() == Lbl){
        i--;
    }
    
    Node_ptr newNode = Node_ptr(new Node {loc, i});
    
    //if the node starts with a label but was not in the map, add it to the map
    if(label != ""){
          map[label] = newNode;
    }

    return newNode;
}

int Flow::findLabel(std::string label){
    for(int i = 0; i<vec.size(); i++){
        if(vec[i]->getType() == Lbl){
            if(std::dynamic_pointer_cast<LBL>(vec[i])->lbl == label){
                return i;
            }
        }
    }
    return -1;
}


Inst_ptr Node::getEnd(Inst_vec vec){
   return vec[end];
}

