#ifndef H_SKILLTREE_H
#define H_SKILLTREE_H
/*
* file created at 12/18/2026 by Kevin H
*
*/
#include<string>
#include "Node.hpp"
namespace SkillTree
{


    
    

    
    /*
    *   the class that holds all skill trees
    *       master 
    *       world
    *       etc
    */
    class Tree
    {
    private:
        FirstNode *FN;
        std::string TreeName;

    public:
        Tree(void *Data); // Build the tree from the save data 
        ~Tree();
    };
    
    Tree::Tree(void *data)
    {
        
    }
    
    
    




    
    

} // namespace SkillTree



#endif