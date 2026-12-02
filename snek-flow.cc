#include <variant>
#include <string>
#include "snek-ast.hh"
#include "snek-check.hh"
#include "snek-inst.hh"
#include "snek-flow.hh"

Flow::Flow(Inst_vec v){
    vec = v;

    string_lbr = Node_ptr(new Node {-1, -1});

    std::shared_ptr<Node_map> nodeMap = std::shared_ptr<Node_map>(new Node_map());

    head = nodeFromLoc(findLabel("main"), *nodeMap, nullptr);

    //createGraph(*nodeMap, nullptr, head);
}

void Flow::createGraph(Node_map nodeMap, Node_ptr returnNode, Node_ptr currentNode){
    std::string label;
    Node_ptr nextNode;
    //std::shared_ptr<Node_map> functionMap; //might be bad? idk

    switch(currentNode->getEnd(vec)->getType()){
      case Cll:
        std::printf("call\n");
        //create node following CLL (the return location)

        //we may call as the last line of a file. 
        if(currentNode->end == vec.size()-1){ 
            std::printf("file ends with call)\n");
            

            label = std::dynamic_pointer_cast<CLL>(currentNode->getEnd(vec))->lbl;  
            createChild(label, nodeMap, currentNode, nullptr);

            return;
        }
        
        printf("call is to %s\n", std::dynamic_pointer_cast<CLL>(currentNode->getEnd(vec))->lbl.c_str());

        nextNode = nodeFromLoc((currentNode->end)+1, nodeMap, returnNode);
        
        std::printf("finished creating node following call to %s, starting function nodes\n", std::dynamic_pointer_cast<CLL>(currentNode->getEnd(vec))->lbl.c_str());

        //create graph for the function call
        label = std::dynamic_pointer_cast<CLL>(currentNode->getEnd(vec))->lbl;
        createChild(label, nodeMap, currentNode, nextNode);

        std::printf("finished function nodes, returning from call to %s\n", std::dynamic_pointer_cast<CLL>(currentNode->getEnd(vec))->lbl.c_str());

       break;

      case Jmp:

        std::printf("jump\n");
        label = std::dynamic_pointer_cast<JMP>(currentNode->getEnd(vec))->lbl;
        createChild(label, nodeMap, currentNode, returnNode);
         
        std::printf("finished creating jump target\n");
        
        break;

      case Bra:
        std::printf("bra\n");
        //create true child

        std::printf("starting true child\n");
        label = std::dynamic_pointer_cast<BRA>(currentNode->getEnd(vec))->lblt;
        createChild(label, nodeMap, currentNode, returnNode);

        std::printf("finished creating true child, starting false child\n");
        //create false child
        label = std::dynamic_pointer_cast<BRA>(currentNode->getEnd(vec))->lblf;
        createChild(label, nodeMap, currentNode, returnNode);

        std::printf("finished creating false child\n");
        break;

      case Brz:

        std::printf("brz\n");

        std::printf("starting true child\n");
        label = std::dynamic_pointer_cast<BRZ>(currentNode->getEnd(vec))->lblt;
        createChild( label, nodeMap, currentNode, returnNode);
        std::printf("finished creating true child, starting false child\n");
        label = std::dynamic_pointer_cast<BRZ>(currentNode->getEnd(vec))->lblf;
        createChild( label, nodeMap, currentNode, returnNode);
        std::printf("finished creating false child\n");
        break;

      case Rtn:

        std::printf("rtn\n");
        currentNode->children.push_back(returnNode);
        if(returnNode){
          returnNode->parents.push_back(currentNode);
        } 
        break;


      case Lbl:
        std::printf("Label\n");
      case Other:

        std::printf("other\n");
        if(currentNode->end == vec.size()-1){
            std::printf("done exploring (end of file)\n");
            return;
        }
        
        std::printf("creating following node \n");
        nextNode = nodeFromLoc(currentNode->end+1, nodeMap, returnNode);
        currentNode->children.push_back(nextNode);
        nextNode->parents.push_back(currentNode);
        //createGraph( nodeMap, returnNode, nextNode);
        std::printf("done creating following node \n");
      break;

      default:
       throw std::runtime_error("somehow got a node to end on something weird");
    }

}

Node_ptr Flow::createChild(std::string label, Node_map &nodeMap, Node_ptr currentNode, Node_ptr returnNode){
      Node_ptr child = nodeFromLoc(findLabel(label), nodeMap, returnNode);
      printf("made/found child\n");
      child->parents.push_back(currentNode);  
      currentNode->children.push_back(child);
      //problem is that we run this even if the child has already been explored because we can find the child in the map.
      //createGraph(nodeMap, returnNode, child);
      return child;
}

Node_ptr Flow::nodeFromLoc(int loc, Node_map &map, Node_ptr returnNode){
    
    if(loc == -1){ //we are being pointed into the dark and foul lands of the string library
        return string_lbr;
    }
  
    int i = loc;//start this at loc so that if our block is a single line containing a control flow instruction we check the first line

    //if this is a LBL, check for it in the map
    std::string label = "";
    if (vec[loc]->getType() == Lbl){
      label = std::dynamic_pointer_cast<LBL>(vec[loc])->lbl;
      printf("looking for label %s\n", label.c_str());
      if(map.count(label)>0){
          printf("found it!\n ");
          return map[label];
      }

      //prevent us from producing one-line blocks for labels 
      i++; 
    }

    //set i to the index of the next control flow instruction
    while(vec[i]->getType() == Other && i < vec.size()-1){
        i++;
    }
    printf("found i %d\n", i);

    //if we end on a label, the block should end on the instruction preceding the label
    if(vec[i]->getType() == Lbl || i > vec.size() ){ //I think this extra condition is required in case the final line of the program is a  label
        std::printf("end on a label\n");
        i--;
    }
    
    std::printf("created node %d, %d\n", loc, i);
    Node_ptr newNode = Node_ptr(new Node {loc, i});
    
    //if the node starts with a label but was not in the map, add it to the map
    if(label != ""){
          map[label] = newNode;
    }

    createGraph(map, returnNode, newNode);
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
   if(end > vec.size()){
       throw std::runtime_error("bad node end");
   }
   return vec[end];
}

