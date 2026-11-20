#include <variant>
#include <string>
#include "snek-ast.hh"
#include "snek-check.hh"
#include "snek-inst.hh"
#include "snek-flow.hh"

Flow::Flow(Inst_vec vec){
    vec = vec;

    Node_map nodeMap = new Node_map();
    head = nodeFromLoc(findLbl("main"), nodeMap);
    createGraph(nodeMap, nullptr, head);
}

void Flow::createGraph(Node_map nodeMap, Node_ptr returnNode, Node_ptr currentNode){

    switch(currentNode->getEnd()->getType()){
      case Cll:
        
        //create node following CLL (the return location)
        Node_ptr nextNode = nodeFromLoc((currentNode->end)+1, nodeMap);
        
        //create graph for the function call
        std::string label = dynamic_cast<std::shared_ptr<CLL>>(currentNode->getEnd())->lbl;
        Node_map functionMap = new Node_map();
        create_child(label, functionMap, currentNode, nextNode);

       break;

      case Jmp:
        std::string label = dynamic_cast<std::shared_ptr<JMP>>(currentNode->getEnd())->lbl;
        createChild(label, nodeMap, currentNode, returnNode);
        
        break;

      case Bra:
        
        //create true child
        std::string label = dynamic_cast<std::shared_ptr<BRA>>(currentNode->getEnd())->lblt;
        createChild(label, nodeMap, currentNode, returnNode);
        //create false child
        label = dynamic_cast<std::shared_ptr<BRA>>(currentNode->getEnd())->lblf;
        createChild(label, nodeMap, currentNode, returnNode);
        break;

      case Brz:
        std::string label = dynamic_cast<std::shared_ptr<BRZ>>(currentNode->getEnd())->lblt;
        createChild( label, nodeMap, currentNode, returnNode);
        label = dynamic_cast<std::shared_ptr<BRZ>>(currentNode->getEnd())->lblf;
        createChild( label, nodeMap, currentNode, returnNode);
        break;

      case Rtn:
        currentNode->children.push_back(returnNode);
        if(returnNode){
          returnNode->parents.push_back(currentNode);
        } 
        break;

      case Other:
        Node_ptr nextNode = nodeFromLoc(currentNode->end+1, nodeMap);
        currentNode->children.push_back(nextNode);
        nextNode->parents.push_back(currentNode);
        createGraph( nodeMap, returnNode, nextNode);
      break;

      default:
        throw runtime_error("somehow got a node to end on something weird");
    }

}

Node_ptr Flow::createChild(std::string label, Node_map &nodeMap, Node_ptr currentNode, Node_ptr returnNode){
      Node_ptr child = nodeFromLoc(findLbl(lbl), nodeMap);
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

      label = dynamic_cast<std::shared_ptr<LBL>>(vec[loc])->lbl;
      if(map.contains(label)){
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
    
    Node_ptr newNode== new Node_ptr {new Node {loc, i}};
    
    //if the node starts with a label but was not in the map, add it to the map
    if(label != ""){
          map[label] = newNode;
    }

    return newNode;
}

int Flow::findLabel(std::string label){
    for(int i = 0; i<vec.size(); i++){
        if(vec[i]->getType() == LBL){
            if(dynamic_cast<std::shared_ptr<LBL>>(vec[i])->lbl == label){
                return i;
            }
        }
    }
    return -1;
}


Inst_ptr Node::getEnd(Inst_vec vec){
   return vec[end];
}

