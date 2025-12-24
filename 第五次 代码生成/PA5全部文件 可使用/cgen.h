#ifndef CGEN_H
#define CGEN_H

#include <assert.h>
#include <stdio.h>
#include "emit.h"
#include "cool-tree.h"
#include "symtab.h"
#include <vector>
#include <map>
#include <iostream>
#include <algorithm>

using namespace std;

enum Basicness     {Basic, NotBasic};
#define TRUE 1
#define FALSE 0

// 1. 全局 Label 计数器声明
extern int cgen_label_counter;

class CgenClassTable;
typedef CgenClassTable *CgenClassTableP;

class CgenNode;
typedef CgenNode *CgenNodeP;

class Environment {
private:
   SymbolTable<Symbol, int> vars;
   SymbolTable<Symbol, int> params;
   int current_stack_offset; 
   // label_counter 已移除，改用全局

public:
   CgenNodeP cur_class;

   Environment() : current_stack_offset(0), cur_class(NULL) {
       vars.enterscope();
       params.enterscope();
   }

   void enterscope() {
       vars.enterscope();
   }

   void exitscope() {
       vars.exitscope();
   }
   
   void add_var(Symbol s) {
       vars.addid(s, new int(current_stack_offset));
       current_stack_offset++;
   }
   
   void remove_var() {
       current_stack_offset--;
   }

   void add_param(Symbol s, int index) {
       params.addid(s, new int(index));
   }

   void clear_params() {
       params.exitscope();
       params.enterscope();
   }

   int lookup_var(Symbol s) {
       int *offset = vars.lookup(s);
       if (offset) return current_stack_offset - 1 - *offset;
       return -1;
   }

   int lookup_param(Symbol s) {
       int *offset = params.lookup(s);
       if (offset) return *offset;
       return -1;
   }
   
   int lookup_attrib(Symbol s);

   // 2. 使用全局计数器
   int next_label() { return cgen_label_counter++; }
   
   // 3. 关键：手动更新栈偏移的函数
   void on_push() { current_stack_offset++; }
   
   void push_var(Symbol s) { add_var(s); }
   void pop_var() { remove_var(); }
};

class CgenClassTable : public SymbolTable<Symbol,CgenNode> {
private:
   std::vector<CgenNodeP> nds; 
   ostream& str;
   int stringclasstag;
   int intclasstag;
   int boolclasstag;

   std::map<Symbol, int> class_tags;
   std::vector<CgenNode*> nodes_linear; 

   void code_global_data();
   void code_global_text();
   void code_bools(int);
   void code_select_gc();
   void code_constants();
   
   void code_class_nameTab();
   void code_class_objTab();
   void code_dispatchTabs();
   void code_protObjs();
   void code_class_inits();
   void code_class_methods();

   void install_basic_classes();
   void install_class(CgenNodeP nd);
   void install_classes(Classes cs);
   void build_inheritance_tree();
   void set_relations(CgenNodeP nd);
   
public:
   CgenClassTable(Classes, ostream& str);
   void code();
   CgenNodeP root();
   int get_tag(Symbol s) { return class_tags[s]; }
   std::vector<CgenNode*>& get_all_nodes() { return nodes_linear; }
   // Helper for lookup
   CgenNode* lookup_class(Symbol s) { return probe(s); }
};

class CgenNode : public class__class {
private: 
   CgenNodeP parentnd;                        
   std::vector<CgenNodeP> children; 
   Basicness basic_status;                    
   
   std::vector<attr_class*> full_attribs;
   std::vector<method_class*> full_methods;

public:
   int class_tag;

   CgenNode(Class_ c,
            Basicness bstatus,
            CgenClassTableP class_table);

   void add_child(CgenNodeP child);
   std::vector<CgenNodeP>& get_children() { return children; } 
   void set_parentnd(CgenNodeP p);
   CgenNodeP get_parentnd() { return parentnd; }
   int basic() { return (basic_status == Basic); }
   
   std::vector<attr_class*> get_full_attribs();
   int get_attrib_offset(Symbol name);
   
   std::vector<method_class*> get_full_methods();
   int get_method_offset(Symbol name);
   Symbol get_method_class(Symbol name); 

   void code_protObj(ostream& s);
   void code_init(ostream& s);
   void code_methods(ostream& s);
};

class BoolConst 
{
 private: 
  int val;
 public:
  BoolConst(int);
  void code_def(ostream&, int boolclasstag);
  void code_ref(ostream&) const;
};

#endif
