//**************************************************************
//
// Code generator SKELETON
//
//**************************************************************

#include "cgen.h"
#include "cgen_gc.h"
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

extern void emit_string_constant(ostream& str, char *s);
extern int cgen_debug;

// Global pointer to access class table from AST nodes
CgenClassTable *global_classtable = NULL;

// 1. 定义全局 Label 计数器
int cgen_label_counter = 0;

//////////////////////////////////////////////////////////////////////
//
// Symbols
//
//////////////////////////////////////////////////////////////////////
Symbol 
       arg,
       arg2,
       Bool,
       concat,
       cool_abort,
       cool_copy, 
       Int,
       in_int,
       in_string,
       IO,
       length,
       Main,
       main_meth,
       No_class,
       No_type,
       Object,
       out_int,
       out_string,
       prim_slot,
       self,
       SELF_TYPE,
       Str,
       str_field,
       substr,
       type_name,
       val;

static void initialize_constants(void)
{
  arg         = idtable.add_string("arg");
  arg2        = idtable.add_string("arg2");
  Bool        = idtable.add_string("Bool");
  concat      = idtable.add_string("concat");
  cool_abort  = idtable.add_string("abort");
  cool_copy   = idtable.add_string("copy");
  Int         = idtable.add_string("Int");
  in_int      = idtable.add_string("in_int");
  in_string   = idtable.add_string("in_string");
  IO          = idtable.add_string("IO");
  length      = idtable.add_string("length");
  Main        = idtable.add_string("Main");
  main_meth   = idtable.add_string("main");
  No_class    = idtable.add_string("_no_class");
  No_type     = idtable.add_string("_no_type");
  Object      = idtable.add_string("Object");
  out_int     = idtable.add_string("out_int");
  out_string  = idtable.add_string("out_string");
  prim_slot   = idtable.add_string("_prim_slot");
  self        = idtable.add_string("self");
  SELF_TYPE   = idtable.add_string("SELF_TYPE");
  Str         = idtable.add_string("String");
  str_field   = idtable.add_string("_str_field");
  substr      = idtable.add_string("substr");
  type_name   = idtable.add_string("type_name");
  val         = idtable.add_string("_val");
}

static char *gc_init_names[] =
  { "_NoGC_Init", "_GenGC_Init", "_ScnGC_Init" };
static char *gc_collect_names[] =
  { "_NoGC_Collect", "_GenGC_Collect", "_ScnGC_Collect" };


//  BoolConst is a class that implements code generation for operations
//  on the two booleans, which are given global names here.
BoolConst falsebool(FALSE);
BoolConst truebool(TRUE);

//*********************************************************
//
// Define method for code generation
//
//*********************************************************

void program_class::cgen(ostream &os) 
{
  initialize_constants();
  global_classtable = new CgenClassTable(classes,os);
  global_classtable->code();
}


//////////////////////////////////////////////////////////////////////////////
//
//  emit_* procedures
//
//////////////////////////////////////////////////////////////////////////////

static void emit_load(char *dest_reg, int offset, char *source_reg, ostream& s)
{
  s << LW << dest_reg << " " << offset * WORD_SIZE << "(" << source_reg << ")" 
    << endl;
}

static void emit_store(char *source_reg, int offset, char *dest_reg, ostream& s)
{
  s << SW << source_reg << " " << offset * WORD_SIZE << "(" << dest_reg << ")"
      << endl;
}

static void emit_load_imm(char *dest_reg, int val, ostream& s)
{ s << LI << dest_reg << " " << val << endl; }

static void emit_load_address(char *dest_reg, char *address, ostream& s)
{ s << LA << dest_reg << " " << address << endl; }

static void emit_partial_load_address(char *dest_reg, ostream& s)
{ s << LA << dest_reg << " "; }

static void emit_load_bool(char *dest, const BoolConst& b, ostream& s)
{
  emit_partial_load_address(dest,s);
  b.code_ref(s);
  s << endl;
}

static void emit_load_string(char *dest, StringEntry *str, ostream& s)
{
  emit_partial_load_address(dest,s);
  str->code_ref(s);
  s << endl;
}

static void emit_load_int(char *dest, IntEntry *i, ostream& s)
{
  emit_partial_load_address(dest,s);
  i->code_ref(s);
  s << endl;
}

static void emit_move(char *dest_reg, char *source_reg, ostream& s)
{ s << MOVE << dest_reg << " " << source_reg << endl; }

static void emit_neg(char *dest, char *src1, ostream& s)
{ s << NEG << dest << " " << src1 << endl; }

static void emit_add(char *dest, char *src1, char *src2, ostream& s)
{ s << ADD << dest << " " << src1 << " " << src2 << endl; }

static void emit_addu(char *dest, char *src1, char *src2, ostream& s)
{ s << ADDU << dest << " " << src1 << " " << src2 << endl; }

static void emit_addiu(char *dest, char *src1, int imm, ostream& s)
{ s << ADDIU << dest << " " << src1 << " " << imm << endl; }

static void emit_div(char *dest, char *src1, char *src2, ostream& s)
{ s << DIV << dest << " " << src1 << " " << src2 << endl; }

static void emit_mul(char *dest, char *src1, char *src2, ostream& s)
{ s << MUL << dest << " " << src1 << " " << src2 << endl; }

static void emit_sub(char *dest, char *src1, char *src2, ostream& s)
{ s << SUB << dest << " " << src1 << " " << src2 << endl; }

static void emit_sll(char *dest, char *src1, int num, ostream& s)
{ s << SLL << dest << " " << src1 << " " << num << endl; }

static void emit_jalr(char *dest, ostream& s)
{ s << JALR << "\t" << dest << endl; }

static void emit_jal(char *address,ostream &s)
{ s << JAL << address << endl; }

static void emit_return(ostream& s)
{ s << RET << endl; }

static void emit_gc_assign(ostream& s)
{ s << JAL << "_GenGC_Assign" << endl; }

static void emit_disptable_ref(Symbol sym, ostream& s)
{  s << sym << DISPTAB_SUFFIX; }

static void emit_init_ref(Symbol sym, ostream& s)
{ s << sym << CLASSINIT_SUFFIX; }

static void emit_label_ref(int l, ostream &s)
{ s << "label" << l; }

static void emit_protobj_ref(Symbol sym, ostream& s)
{ s << sym << PROTOBJ_SUFFIX; }

static void emit_method_ref(Symbol classname, Symbol methodname, ostream& s)
{ s << classname << METHOD_SEP << methodname; }

static void emit_label_def(int l, ostream &s)
{
  emit_label_ref(l,s);
  s << ":" << endl;
}

static void emit_beqz(char *source, int label, ostream &s)
{
  s << BEQZ << source << " ";
  emit_label_ref(label,s);
  s << endl;
}

static void emit_beq(char *src1, char *src2, int label, ostream &s)
{
  s << BEQ << src1 << " " << src2 << " ";
  emit_label_ref(label,s);
  s << endl;
}

static void emit_bne(char *src1, char *src2, int label, ostream &s)
{
  s << BNE << src1 << " " << src2 << " ";
  emit_label_ref(label,s);
  s << endl;
}

static void emit_bleq(char *src1, char *src2, int label, ostream &s)
{
  s << BLEQ << src1 << " " << src2 << " ";
  emit_label_ref(label,s);
  s << endl;
}

static void emit_blt(char *src1, char *src2, int label, ostream &s)
{
  s << BLT << src1 << " " << src2 << " ";
  emit_label_ref(label,s);
  s << endl;
}

static void emit_blti(char *src1, int imm, int label, ostream &s)
{
  s << BLT << src1 << " " << imm << " ";
  emit_label_ref(label,s);
  s << endl;
}

static void emit_bgti(char *src1, int imm, int label, ostream &s)
{
  s << BGT << src1 << " " << imm << " ";
  emit_label_ref(label,s);
  s << endl;
}

static void emit_branch(int l, ostream& s)
{
  s << BRANCH;
  emit_label_ref(l,s);
  s << endl;
}

//
// Push a register on the stack. The stack grows towards smaller addresses.
//
static void emit_push(char *reg, ostream& str)
{
  emit_store(reg,0,SP,str);
  emit_addiu(SP,SP,-4,str);
}

//
// Fetch the integer value in an Int object.
//
static void emit_fetch_int(char *dest, char *source, ostream& s)
{ emit_load(dest, DEFAULT_OBJFIELDS, source, s); }

//
// Emits code to store the integer value contained in register source
// into the Integer object pointed to by dest.
//
static void emit_store_int(char *source, char *dest, ostream& s)
{ emit_store(source, DEFAULT_OBJFIELDS, dest, s); }


static void emit_test_collector(ostream &s)
{
  emit_push(ACC, s);
  emit_move(ACC, SP, s); // stack end
  emit_move(A1, ZERO, s); // allocate nothing
  s << JAL << gc_collect_names[cgen_Memmgr] << endl;
  emit_addiu(SP,SP,4,s);
  emit_load(ACC,0,SP,s);
}

static void emit_gc_check(char *source, ostream &s)
{
  if (source != (char*)A1) emit_move(A1, source, s);
  s << JAL << "_gc_check" << endl;
}

///////////////////////////////////////////////////////////////////////////////
//
// StringEntry, IntEntry, BoolConst definitions
//
///////////////////////////////////////////////////////////////////////////////

void StringEntry::code_ref(ostream& s)
{
  s << STRCONST_PREFIX << index;
}

void StringEntry::code_def(ostream& s, int stringclasstag)
{
  IntEntryP lensym = inttable.add_int(len);
  s << WORD << "-1" << endl;
  code_ref(s);  s  << LABEL                                             
      << WORD << stringclasstag << endl                                 
      << WORD << (DEFAULT_OBJFIELDS + STRING_SLOTS + (len+4)/4) << endl 
      << WORD;
      s << Str << DISPTAB_SUFFIX << endl;                     
      s << WORD;  lensym->code_ref(s);  s << endl;            
  emit_string_constant(s,str);                                
  s << ALIGN;                                                 
}

void StrTable::code_string_table(ostream& s, int stringclasstag)
{  
  for (List<StringEntry> *l = tbl; l; l = l->tl())
    l->hd()->code_def(s,stringclasstag);
}

void IntEntry::code_ref(ostream &s)
{
  s << INTCONST_PREFIX << index;
}

void IntEntry::code_def(ostream &s, int intclasstag)
{
  s << WORD << "-1" << endl;
  code_ref(s);  s << LABEL                                
      << WORD << intclasstag << endl                      
      << WORD << (DEFAULT_OBJFIELDS + INT_SLOTS) << endl  
      << WORD; 
      s << Int << DISPTAB_SUFFIX << endl;                 
      s << WORD << str << endl;                           
}

void IntTable::code_string_table(ostream &s, int intclasstag)
{
  for (List<IntEntry> *l = tbl; l; l = l->tl())
    l->hd()->code_def(s,intclasstag);
}

BoolConst::BoolConst(int i) : val(i) { assert(i == 0 || i == 1); }

void BoolConst::code_ref(ostream& s) const
{
  s << BOOLCONST_PREFIX << val;
}
  
void BoolConst::code_def(ostream& s, int boolclasstag)
{
  s << WORD << "-1" << endl;
  code_ref(s);  s << LABEL                                  
      << WORD << boolclasstag << endl                       
      << WORD << (DEFAULT_OBJFIELDS + BOOL_SLOTS) << endl   
      << WORD;
      s << Bool << DISPTAB_SUFFIX << endl;             
      s << WORD << val << endl;                             
}

//////////////////////////////////////////////////////////////////////////////
//
//  CgenClassTable methods
//
//////////////////////////////////////////////////////////////////////////////

void CgenClassTable::code_global_data()
{
  Symbol main    = idtable.lookup_string(MAINNAME);
  Symbol string  = idtable.lookup_string(STRINGNAME);
  Symbol integer = idtable.lookup_string(INTNAME);
  Symbol boolc   = idtable.lookup_string(BOOLNAME);

  str << "\t.data\n" << ALIGN;
  str << GLOBAL << CLASSNAMETAB << endl;
  str << GLOBAL; emit_protobj_ref(main,str);    str << endl;
  str << GLOBAL; emit_protobj_ref(integer,str); str << endl;
  str << GLOBAL; emit_protobj_ref(string,str);  str << endl;
  str << GLOBAL; falsebool.code_ref(str);  str << endl;
  str << GLOBAL; truebool.code_ref(str);   str << endl;
  str << GLOBAL << INTTAG << endl;
  str << GLOBAL << BOOLTAG << endl;
  str << GLOBAL << STRINGTAG << endl;

  str << INTTAG << LABEL
      << WORD << intclasstag << endl;
  str << BOOLTAG << LABEL 
      << WORD << boolclasstag << endl;
  str << STRINGTAG << LABEL 
      << WORD << stringclasstag << endl;    
}

void CgenClassTable::code_global_text()
{
  str << GLOBAL << HEAP_START << endl
      << HEAP_START << LABEL 
      << WORD << 0 << endl
      << "\t.text" << endl
      << GLOBAL;
  emit_init_ref(idtable.add_string("Main"), str);
  str << endl << GLOBAL;
  emit_init_ref(idtable.add_string("Int"),str);
  str << endl << GLOBAL;
  emit_init_ref(idtable.add_string("String"),str);
  str << endl << GLOBAL;
  emit_init_ref(idtable.add_string("Bool"),str);
  str << endl << GLOBAL;
  emit_method_ref(idtable.add_string("Main"), idtable.add_string("main"), str);
  str << endl;
}

void CgenClassTable::code_bools(int boolclasstag)
{
  falsebool.code_def(str,boolclasstag);
  truebool.code_def(str,boolclasstag);
}

void CgenClassTable::code_select_gc()
{
  str << GLOBAL << "_MemMgr_INITIALIZER" << endl;
  str << "_MemMgr_INITIALIZER:" << endl;
  str << WORD << gc_init_names[cgen_Memmgr] << endl;
  str << GLOBAL << "_MemMgr_COLLECTOR" << endl;
  str << "_MemMgr_COLLECTOR:" << endl;
  str << WORD << gc_collect_names[cgen_Memmgr] << endl;
  str << GLOBAL << "_MemMgr_TEST" << endl;
  str << "_MemMgr_TEST:" << endl;
  str << WORD << (cgen_Memmgr_Test == GC_TEST) << endl;
}

void CgenClassTable::code_constants()
{
  code_bools(boolclasstag);
  code_class_nameTab();
  code_class_objTab();
}

void recursive_linearize(CgenNodeP nd, std::vector<CgenNode*> &nodes) {
    if (!nd) return;
    nodes.push_back(nd);
    for(CgenNodeP child : nd->get_children()) {
        recursive_linearize(child, nodes);
    }
}

CgenClassTable::CgenClassTable(Classes classes, ostream& s) : nds(), str(s)
{
   enterscope();
   if (cgen_debug) cout << "Building CgenClassTable" << endl;
   install_basic_classes();
   install_classes(classes);
   build_inheritance_tree();
   
   nodes_linear.clear();
   recursive_linearize(root(), nodes_linear);
}

void CgenClassTable::code()
{
   for(size_t i=0; i<nodes_linear.size(); ++i) {
       CgenNode* node = nodes_linear[i];
       node->class_tag = i;
       class_tags[node->get_name()] = i;
       
       if (node->get_name() == Int) intclasstag = i;
       else if (node->get_name() == Bool) boolclasstag = i;
       else if (node->get_name() == Str) stringclasstag = i;
   }

  if (cgen_debug) cout << "coding global data" << endl;
  code_global_data();

  if (cgen_debug) cout << "choosing gc" << endl;
  code_select_gc();

  if (cgen_debug) cout << "coding constants" << endl;
  
  stringtable.add_string("");
  inttable.add_string("0");
  stringtable.code_string_table(str, stringclasstag);
  inttable.code_string_table(str, intclasstag);
  code_bools(boolclasstag);

  if (cgen_debug) cout << "coding class tables" << endl;
  code_class_nameTab();
  code_class_objTab();
  code_dispatchTabs();
  code_protObjs();

  if (cgen_debug) cout << "coding global text" << endl;
  code_global_text();

  if (cgen_debug) cout << "coding class inits and methods" << endl;
  code_class_inits();
  code_class_methods();
}

void CgenClassTable::code_class_nameTab() {
    str << CLASSNAMETAB << LABEL;
    for(CgenNode* node : nodes_linear) {
        str << WORD;
        StringEntry* entry = stringtable.lookup_string(node->get_name()->get_string());
        entry->code_ref(str);
        str << endl;
    }
}

void CgenClassTable::code_class_objTab() {
    str << CLASSOBJTAB << LABEL;
    for(CgenNode* node : nodes_linear) {
        str << WORD; emit_protobj_ref(node->get_name(), str); str << endl;
        str << WORD; emit_init_ref(node->get_name(), str); str << endl;
    }
}

void CgenClassTable::code_dispatchTabs() {
    for(CgenNode* node : nodes_linear) {
        emit_disptable_ref(node->get_name(), str);
        str << LABEL;
        std::vector<method_class*> methods = node->get_full_methods();
        for(method_class* method : methods) {
            str << WORD;
            Symbol defined_in = node->get_method_class(method->name);
            emit_method_ref(defined_in, method->name, str);
            str << endl;
        }
    }
}

void CgenClassTable::code_protObjs() {
    for(CgenNode* node : nodes_linear) {
        node->code_protObj(str);
    }
}

void CgenClassTable::code_class_inits() {
    for(CgenNode* node : nodes_linear) {
        node->code_init(str);
    }
}

void CgenClassTable::code_class_methods() {
    for(CgenNode* node : nodes_linear) {
        node->code_methods(str);
    }
}

CgenNodeP CgenClassTable::root()
{
   return probe(Object);
}

void CgenClassTable::install_basic_classes()
{
  Symbol filename = stringtable.add_string("<basic class>");

  addid(No_class,
	new CgenNode(class_(No_class,No_class,nil_Features(),filename),
			    Basic,this));
  addid(SELF_TYPE,
	new CgenNode(class_(SELF_TYPE,No_class,nil_Features(),filename),
			    Basic,this));
  addid(prim_slot,
	new CgenNode(class_(prim_slot,No_class,nil_Features(),filename),
			    Basic,this));

  install_class(
   new CgenNode(
    class_(Object, 
	   No_class,
	   append_Features(
           append_Features(
           single_Features(method(cool_abort, nil_Formals(), Object, no_expr())),
           single_Features(method(type_name, nil_Formals(), Str, no_expr()))),
           single_Features(method(cool_copy, nil_Formals(), SELF_TYPE, no_expr()))), 
	   filename),
    Basic,this));

   install_class(
    new CgenNode(
     class_(IO, 
            Object,
            append_Features(
            append_Features(
            append_Features(
            single_Features(method(out_string, single_Formals(formal(arg, Str)),
                        SELF_TYPE, no_expr())),
            single_Features(method(out_int, single_Formals(formal(arg, Int)),
                        SELF_TYPE, no_expr()))),
            single_Features(method(in_string, nil_Formals(), Str, no_expr()))),
            single_Features(method(in_int, nil_Formals(), Int, no_expr()))),
	   filename),	    
    Basic,this));

   install_class(
    new CgenNode(
     class_(Int, 
	    Object,
            single_Features(attr(val, prim_slot, no_expr())),
	    filename),
     Basic,this));

    install_class(
     new CgenNode(
      class_(Bool, Object, single_Features(attr(val, prim_slot, no_expr())),filename),
      Basic,this));

   install_class(
    new CgenNode(
      class_(Str, 
	     Object,
             append_Features(
             append_Features(
             append_Features(
             append_Features(
             single_Features(attr(val, Int, no_expr())),
            single_Features(attr(str_field, prim_slot, no_expr()))),
            single_Features(method(length, nil_Formals(), Int, no_expr()))),
            single_Features(method(concat, 
				   single_Formals(formal(arg, Str)),
				   Str, 
				   no_expr()))),
	    single_Features(method(substr, 
				   append_Formals(single_Formals(formal(arg, Int)), 
						  single_Formals(formal(arg2, Int))),
				   Str, 
				   no_expr()))),
	     filename),
        Basic,this));
}

void CgenClassTable::install_class(CgenNodeP nd)
{
  Symbol name = nd->get_name();
  if (probe(name)) return;
  nds.push_back(nd); 
  addid(name,nd);
}

void CgenClassTable::install_classes(Classes cs)
{
  for(int i = cs->first(); cs->more(i); i = cs->next(i))
    install_class(new CgenNode(cs->nth(i),NotBasic,this));
}

void CgenClassTable::build_inheritance_tree()
{
  for(CgenNodeP node : nds) {
      set_relations(node);
  }
}

void CgenClassTable::set_relations(CgenNodeP nd)
{
  CgenNode *parent_node = probe(nd->get_parent());
  nd->set_parentnd(parent_node);
  parent_node->add_child(nd);
}

CgenNode::CgenNode(Class_ nd, Basicness bstatus, CgenClassTableP ct) :
   class__class((const class__class &) *nd),
   parentnd(NULL),
   children(), 
   basic_status(bstatus)
{ 
   stringtable.add_string(name->get_string());
}

void CgenNode::add_child(CgenNodeP n)
{
  children.push_back(n); 
}

void CgenNode::set_parentnd(CgenNodeP p)
{
  assert(parentnd == NULL);
  assert(p != NULL);
  parentnd = p;
}

std::vector<attr_class*> CgenNode::get_full_attribs() {
    if(!full_attribs.empty()) return full_attribs;
    
    if(parentnd && name != Object) {
        full_attribs = parentnd->get_full_attribs();
    }
    
    for(int i = features->first(); features->more(i); i = features->next(i)) {
        Feature f = features->nth(i);
        if(!f->IsMethod()) {
            full_attribs.push_back((attr_class*)f);
        }
    }
    return full_attribs;
}

int CgenNode::get_attrib_offset(Symbol name) {
    if(full_attribs.empty()) get_full_attribs();
    for(size_t i=0; i<full_attribs.size(); ++i) {
        if(full_attribs[i]->name == name) return i;
    }
    return -1;
}

std::vector<method_class*> CgenNode::get_full_methods() {
    if(!full_methods.empty()) return full_methods;
    
    if(parentnd && name != Object) {
        full_methods = parentnd->get_full_methods();
    }
    
    for(int i = features->first(); features->more(i); i = features->next(i)) {
        Feature f = features->nth(i);
        if(f->IsMethod()) {
            method_class* m = (method_class*)f;
            bool overriden = false;
            for(size_t j=0; j<full_methods.size(); ++j) {
                if(full_methods[j]->name == m->name) {
                    full_methods[j] = m;
                    overriden = true;
                    break;
                }
            }
            if(!overriden) full_methods.push_back(m);
        }
    }
    return full_methods;
}

Symbol CgenNode::get_method_class(Symbol method_name) {
    for(int i = features->first(); features->more(i); i = features->next(i)) {
        Feature f = features->nth(i);
        if(f->IsMethod() && ((method_class*)f)->name == method_name) return name;
    }
    if(parentnd) return parentnd->get_method_class(method_name);
    return name;
}

int CgenNode::get_method_offset(Symbol name) {
    if(full_methods.empty()) get_full_methods();
    for(size_t i=0; i<full_methods.size(); ++i) {
        if(full_methods[i]->name == name) return i;
    }
    return -1;
}

void CgenNode::code_protObj(ostream& s) {
    s << WORD << "-1" << endl;
    s << name << PROTOBJ_SUFFIX << LABEL;
    s << WORD << class_tag << endl;
    std::vector<attr_class*> attrs = get_full_attribs();
    s << WORD << (DEFAULT_OBJFIELDS + attrs.size()) << endl;
    s << WORD << name << DISPTAB_SUFFIX << endl;
    
    for(attr_class* attr : attrs) {
        s << WORD;
        if(attr->type_decl == Int) {
            IntEntry* zero = inttable.lookup_string("0");
            zero->code_ref(s);
        } else if(attr->type_decl == Bool) {
            falsebool.code_ref(s);
        } else if(attr->type_decl == Str) {
            StringEntry* empty = stringtable.lookup_string("");
            empty->code_ref(s);
        } else {
            s << 0;
        }
        s << endl;
    }
}

void CgenNode::code_init(ostream& s) {
    emit_init_ref(name, s);
    s << LABEL;
    
    emit_addiu(SP, SP, -12, s);
    emit_store(FP, 3, SP, s);
    emit_store(SELF, 2, SP, s);
    emit_store(RA, 1, SP, s);
    emit_addiu(FP, SP, 4, s);
    emit_move(SELF, ACC, s);
    
    if(parentnd && name != Object) {
        s << JAL; emit_init_ref(parentnd->name, s); s << endl;
    }
    
    int start_offset = 0;
    if(parentnd) start_offset = parentnd->get_full_attribs().size();
    
    for(int i = features->first(); features->more(i); i = features->next(i)) {
        Feature f = features->nth(i);
        if(!f->IsMethod()) {
            attr_class* a = (attr_class*)f;
            if(!(a->init->is_no_expr())) { 
                Environment env;
                env.cur_class = this;
                a->init->code(s, env);
                
                int idx = start_offset;
                std::vector<attr_class*> full = get_full_attribs();
                for(size_t k=0; k<full.size(); ++k) {
                    if(full[k] == a) { idx = k; break; }
                }
                emit_store(ACC, DEFAULT_OBJFIELDS + idx, SELF, s);
                
                if(cgen_Memmgr == 1) {
                    emit_addiu(A1, SELF, 4*(DEFAULT_OBJFIELDS+idx), s);
                    emit_gc_assign(s);
                }
            }
        }
    }
    
    emit_move(ACC, SELF, s);
    
    emit_load(FP, 3, SP, s);
    emit_load(SELF, 2, SP, s);
    emit_load(RA, 1, SP, s);
    emit_addiu(SP, SP, 12, s);
    emit_return(s);
}

void CgenNode::code_methods(ostream& s) {
    if(basic()) return;
    
    for(int i = features->first(); features->more(i); i = features->next(i)) {
        Feature f = features->nth(i);
        if(f->IsMethod()) {
            method_class* m = (method_class*)f;
            emit_method_ref(name, m->name, s);
            s << LABEL;
            
            emit_addiu(SP, SP, -12, s);
            emit_store(FP, 3, SP, s);
            emit_store(SELF, 2, SP, s);
            emit_store(RA, 1, SP, s);
            emit_addiu(FP, SP, 4, s);
            emit_move(SELF, ACC, s);
            
            Environment env;
            env.cur_class = this;
            
            int arg_idx = m->formals->len() - 1;
            for(int j = m->formals->first(); m->formals->more(j); j = m->formals->next(j)) {
                Formal fm = m->formals->nth(j);
                env.add_param(fm->get_name(), 3 + arg_idx);
                arg_idx--;
            }
            
            m->expr->code(s, env);
            
            emit_load(FP, 3, SP, s);
            emit_load(SELF, 2, SP, s);
            emit_load(RA, 1, SP, s);
            emit_addiu(SP, SP, 12 + m->formals->len() * 4, s); 
            emit_return(s);
        }
    }
}

int Environment::lookup_attrib(Symbol s) {
    if(cur_class) {
        return cur_class->get_attrib_offset(s);
    }
    return -1;
}

//******************************************************************
//
//   Expression Code Generation
//
//*****************************************************************

void assign_class::code(ostream &s, Environment env) {
    expr->code(s, env);
    
    int idx = env.lookup_var(name);
    if(idx != -1) {
        emit_store(ACC, idx + 1, SP, s);
        if(cgen_Memmgr == 1) {
             emit_addiu(A1, SP, 4*(idx+1), s);
             emit_gc_assign(s);
        }
        return;
    }
    
    idx = env.lookup_param(name);
    if(idx != -1) {
        emit_store(ACC, idx, FP, s);
        if(cgen_Memmgr == 1) {
             emit_addiu(A1, FP, 4*idx, s);
             emit_gc_assign(s);
        }
        return;
    }
    
    idx = env.lookup_attrib(name);
    if(idx != -1) {
        emit_store(ACC, DEFAULT_OBJFIELDS + idx, SELF, s);
        if(cgen_Memmgr == 1) {
             emit_addiu(A1, SELF, 4*(DEFAULT_OBJFIELDS+idx), s);
             emit_gc_assign(s);
        }
        return;
    }
}

void static_dispatch_class::code(ostream &s, Environment env) {
    for(int i = actual->first(); actual->more(i); i = actual->next(i)) {
        actual->nth(i)->code(s, env);
        emit_push(ACC, s);
        // 重要：更新栈偏移
        env.on_push();
    }
    
    expr->code(s, env);
    
    int label_not_void = env.next_label();
    emit_bne(ACC, ZERO, label_not_void, s);
    emit_load_string(ACC, stringtable.lookup_string(env.cur_class->get_filename()->get_string()), s);
    emit_load_imm(T1, 1, s);
    emit_jal("_dispatch_abort", s);
    emit_label_def(label_not_void, s);
    
    std::string class_str = type_name->get_string();
    std::string label = class_str + DISPTAB_SUFFIX;
    emit_load_address(T1, (char*)label.c_str(), s);
    
    int offset = env.cur_class->get_method_offset(name);
    emit_load(T1, offset, T1, s);
    emit_jalr(T1, s);
}

void dispatch_class::code(ostream &s, Environment env) {
    for(int i = actual->first(); actual->more(i); i = actual->next(i)) {
        actual->nth(i)->code(s, env);
        emit_push(ACC, s);
        // 重要：更新栈偏移
        env.on_push();
    }
    
    expr->code(s, env);
    
    int label_not_void = env.next_label();
    emit_bne(ACC, ZERO, label_not_void, s);
    emit_load_string(ACC, stringtable.lookup_string(env.cur_class->get_filename()->get_string()), s);
    emit_load_imm(T1, 1, s);
    emit_jal("_dispatch_abort", s);
    emit_label_def(label_not_void, s);
    
    emit_load(T1, 2, ACC, s);
    
    Symbol type = expr->get_type();
    if(type == SELF_TYPE) type = env.cur_class->get_name();
    
    int offset = 0;
    if (global_classtable) {
        CgenNode* node = global_classtable->lookup_class(type);
        if (node) offset = node->get_method_offset(name);
    }
    
    emit_load(T1, offset, T1, s);
    emit_jalr(T1, s);
}

void cond_class::code(ostream &s, Environment env) {
    pred->code(s, env);
    emit_fetch_int(T1, ACC, s);
    int label_false = env.next_label();
    int label_end = env.next_label();
    
    emit_beqz(T1, label_false, s);
    then_exp->code(s, env);
    emit_branch(label_end, s);
    
    emit_label_def(label_false, s);
    else_exp->code(s, env);
    emit_label_def(label_end, s);
}

void loop_class::code(ostream &s, Environment env) {
    int label_loop = env.next_label();
    int label_end = env.next_label();
    
    emit_label_def(label_loop, s);
    pred->code(s, env);
    emit_fetch_int(T1, ACC, s);
    emit_beqz(T1, label_end, s);
    
    body->code(s, env);
    emit_branch(label_loop, s);
    emit_label_def(label_end, s);
    
    emit_move(ACC, ZERO, s);
}

void typcase_class::code(ostream &s, Environment env) {
    expr->code(s, env);
    
    int label_end = env.next_label();
    int label_abort = env.next_label();
    
    emit_bne(ACC, ZERO, label_abort, s);
    emit_load_string(ACC, stringtable.lookup_string(env.cur_class->get_filename()->get_string()), s);
    emit_load_imm(T1, 1, s);
    emit_jal("_case_abort2", s);
    emit_label_def(label_abort, s);
    
    emit_load(T1, 0, ACC, s); 
    
    std::vector<branch_class*> branches;
    for(int i = cases->first(); cases->more(i); i = cases->next(i)) {
        branches.push_back((branch_class*)cases->nth(i));
    }
    
    auto comparator = [&](branch_class* a, branch_class* b) {
        return global_classtable->get_tag(a->type_decl) > global_classtable->get_tag(b->type_decl);
    };
    std::sort(branches.begin(), branches.end(), comparator);
    
    for(branch_class* b : branches) {
        int label_next_branch = env.next_label();
        int type_tag = global_classtable->get_tag(b->type_decl);
        
        int end_tag = type_tag;
        std::vector<CgenNode*> &nodes = global_classtable->get_all_nodes();
        for(size_t k = type_tag + 1; k < nodes.size(); ++k) {
            CgenNode* p = nodes[k];
            bool is_child = false;
            while(p) {
                if(p->class_tag == type_tag) { is_child = true; break; }
                p = p->get_parentnd();
            }
            if(is_child) end_tag = k;
            else break; 
        }
        
        emit_blti(T1, type_tag, label_next_branch, s);
        emit_bgti(T1, end_tag, label_next_branch, s);
        
        env.add_var(b->name);
        emit_push(ACC, s);
        
        b->expr->code(s, env);
        
        env.remove_var();
        emit_addiu(SP, SP, 4, s);
        emit_branch(label_end, s);
        
        emit_label_def(label_next_branch, s);
    }
    
    emit_jal("_case_abort", s);
    emit_label_def(label_end, s);
}

void block_class::code(ostream &s, Environment env) {
    for(int i = body->first(); body->more(i); i = body->next(i)) {
        body->nth(i)->code(s, env);
    }
}

void let_class::code(ostream &s, Environment env) {
    init->code(s, env);
    
    if(init->is_no_expr()) {
        if(type_decl == Int) {
            emit_load_int(ACC, inttable.lookup_string("0"), s);
        } else if(type_decl == Bool) {
            emit_load_bool(ACC, BoolConst(0), s);
        } else if(type_decl == Str) {
            emit_load_string(ACC, stringtable.lookup_string(""), s);
        } else {
            emit_move(ACC, ZERO, s);
        }
    }
    
    emit_push(ACC, s);
    env.add_var(identifier);
    body->code(s, env);
    env.remove_var();
    emit_addiu(SP, SP, 4, s);
}

void plus_class::code(ostream &s, Environment env) {
    e1->code(s, env);
    emit_push(ACC, s);
    
    // 更新环境偏移，传给e2
    Environment next_env = env;
    next_env.on_push();
    
    e2->code(s, next_env);
    emit_jal("Object.copy", s);
    
    emit_load(T1, 1, SP, s);
    emit_addiu(SP, SP, 4, s);
    
    emit_load(T2, 3, T1, s);
    emit_load(T3, 3, ACC, s);
    emit_add(T3, T2, T3, s);
    emit_store(T3, 3, ACC, s);
}

void sub_class::code(ostream &s, Environment env) {
    e1->code(s, env);
    emit_push(ACC, s);
    
    Environment next_env = env;
    next_env.on_push();
    
    e2->code(s, next_env);
    emit_jal("Object.copy", s); 
    
    emit_load(T1, 1, SP, s);
    emit_addiu(SP, SP, 4, s);
    
    emit_load(T2, 3, T1, s);
    emit_load(T3, 3, ACC, s);
    emit_sub(T3, T2, T3, s);
    emit_store(T3, 3, ACC, s);
}

void mul_class::code(ostream &s, Environment env) {
    e1->code(s, env);
    emit_push(ACC, s);
    
    Environment next_env = env;
    next_env.on_push();
    
    e2->code(s, next_env);
    emit_jal("Object.copy", s);
    
    emit_load(T1, 1, SP, s);
    emit_addiu(SP, SP, 4, s);
    
    emit_load(T2, 3, T1, s);
    emit_load(T3, 3, ACC, s);
    emit_mul(T3, T2, T3, s);
    emit_store(T3, 3, ACC, s);
}

void divide_class::code(ostream &s, Environment env) {
    e1->code(s, env);
    emit_push(ACC, s);
    
    Environment next_env = env;
    next_env.on_push();
    
    e2->code(s, next_env);
    emit_jal("Object.copy", s);
    
    emit_load(T1, 1, SP, s);
    emit_addiu(SP, SP, 4, s);
    
    emit_load(T2, 3, T1, s);
    emit_load(T3, 3, ACC, s);
    emit_div(T3, T2, T3, s);
    emit_store(T3, 3, ACC, s);
}

void neg_class::code(ostream &s, Environment env) {
    e1->code(s, env);
    emit_jal("Object.copy", s);
    emit_load(T1, 3, ACC, s);
    emit_neg(T1, T1, s);
    emit_store(T1, 3, ACC, s);
}

void lt_class::code(ostream &s, Environment env) {
    e1->code(s, env);
    emit_push(ACC, s);
    
    Environment next_env = env;
    next_env.on_push();
    
    e2->code(s, next_env);
    
    emit_load(T1, 1, SP, s);
    emit_addiu(SP, SP, 4, s);
    
    emit_load(T1, 3, T1, s);
    emit_load(T2, 3, ACC, s);
    
    int label_true = env.next_label();
    int label_end = env.next_label();
    
    emit_load_bool(ACC, truebool, s);
    emit_blt(T1, T2, label_true, s);
    emit_load_bool(ACC, falsebool, s);
    emit_label_def(label_true, s);
}

void eq_class::code(ostream &s, Environment env) {
    e1->code(s, env);
    emit_push(ACC, s);
    
    Environment next_env = env;
    next_env.on_push();
    
    e2->code(s, next_env);
    
    emit_load(T1, 1, SP, s);
    emit_addiu(SP, SP, 4, s);
    
    if(e1->type == Int || e1->type == Bool || e1->type == Str) {
        emit_load_bool(ACC, truebool, s);
        emit_beq(T1, ACC, env.next_label(), s); 
        emit_load_bool(ACC, falsebool, s);
        emit_jal("equality_test", s); 
        return; 
    }
    
    int label_true = env.next_label();
    emit_move(T2, ACC, s);
    emit_load_bool(ACC, truebool, s);
    emit_beq(T1, T2, label_true, s);
    emit_load_bool(ACC, falsebool, s);
    emit_label_def(label_true, s);
}

void leq_class::code(ostream &s, Environment env) {
    e1->code(s, env);
    emit_push(ACC, s);
    
    Environment next_env = env;
    next_env.on_push();
    
    e2->code(s, next_env);
    
    emit_load(T1, 1, SP, s);
    emit_addiu(SP, SP, 4, s);
    
    emit_load(T1, 3, T1, s);
    emit_load(T2, 3, ACC, s);
    
    int label_true = env.next_label();
    emit_load_bool(ACC, truebool, s);
    emit_bleq(T1, T2, label_true, s);
    emit_load_bool(ACC, falsebool, s);
    emit_label_def(label_true, s);
}

void comp_class::code(ostream &s, Environment env) {
    e1->code(s, env);
    emit_load(T1, 3, ACC, s);
    
    int label_true = env.next_label();
    emit_load_bool(ACC, truebool, s);
    emit_beqz(T1, label_true, s);
    emit_load_bool(ACC, falsebool, s);
    emit_label_def(label_true, s);
}

void int_const_class::code(ostream& s, Environment env)  
{
  emit_load_int(ACC,inttable.lookup_string(token->get_string()),s);
}

void string_const_class::code(ostream& s, Environment env)
{
  emit_load_string(ACC,stringtable.lookup_string(token->get_string()),s);
}

void bool_const_class::code(ostream& s, Environment env)
{
  emit_load_bool(ACC, BoolConst(val), s);
}

void new__class::code(ostream &s, Environment env) {
    if(type_name == SELF_TYPE) {
        emit_load(T1, 0, SELF, s);
        emit_sll(T1, T1, 3, s); 
        emit_load_address(T2, CLASSOBJTAB, s);
        emit_addu(T2, T2, T1, s);
        
        emit_push(T2, s); 
        emit_load(ACC, 0, T2, s); 
        emit_jal("Object.copy", s);
        
        emit_load(T2, 1, SP, s);
        emit_addiu(SP, SP, 4, s);
        
        emit_load(T2, 1, T2, s); 
        emit_jalr(T2, s);
    } else {
        std::string proto = type_name->get_string();
        proto += PROTOBJ_SUFFIX;
        emit_load_address(ACC, (char*)proto.c_str(), s);
        emit_jal("Object.copy", s);
        
        std::string init = type_name->get_string();
        init += CLASSINIT_SUFFIX;
        emit_jal((char*)init.c_str(), s);
    }
}

void isvoid_class::code(ostream &s, Environment env) {
    e1->code(s, env);
    emit_move(T1, ACC, s);
    emit_load_bool(ACC, truebool, s);
    int label_end = env.next_label();
    emit_beqz(T1, label_end, s);
    emit_load_bool(ACC, falsebool, s);
    emit_label_def(label_end, s);
}

void no_expr_class::code(ostream &s, Environment env) {
    emit_move(ACC, ZERO, s);
}

void object_class::code(ostream &s, Environment env) {
    if(name == self) {
        emit_move(ACC, SELF, s);
        return;
    }
    
    int idx = env.lookup_var(name);
    if(idx != -1) {
        emit_load(ACC, idx + 1, SP, s);
        return;
    }
    
    idx = env.lookup_param(name);
    if(idx != -1) {
        emit_load(ACC, idx, FP, s);
        return;
    }
    
    idx = env.lookup_attrib(name);
    if(idx != -1) {
        emit_load(ACC, DEFAULT_OBJFIELDS + idx, SELF, s);
        return;
    }
}
