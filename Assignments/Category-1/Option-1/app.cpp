// Option 1 part of Assignments/Category-1
// Option 1 (Standard): Console Text Editor.

#include "./app.h"
#include <string>
#include <iostream>
#include <sstream>
#include "DataStructures/TLinkedList.hpp"
#include "DataStructures/TStack.hpp"
#include "VT100.h"
#include <DataStructures/TQueue.hpp>
#include <fstream> 
#include "TAction.h"
#include "TStringSearch.h"
#include <cstring>

#define INRANGE(element,start,end) element >= start && element <= end

// The 
//   Option/1
//     from Address Spcae
//  Text editing program

class TextEditor {
	public:
	friend class TextEditorCmd;
	TDLinkedList<std::string*>* document = new TDLinkedList<std::string*>(true);
	TStack<TAction*>* undoStack = new TStack<TAction*>();
	TStack<TAction*>* redoStack = new TStack<TAction*>();
	TQueue<TDLinkedList<std::string*>*>* printQueue = new TQueue<TDLinkedList<std::string*>*>;
	TStack<cmd_stack_t*>* cmdStack = new TStack<cmd_stack_t*>();
	TStringSearch<TextEditorCmd*>* cmdParser = new TStringSearch<TextEditorCmd*>();

	public: TextEditor() {
		cmdParser->Insert(new TextEditorCmd(Undo,				nullptr, this), "undo");
		cmdParser->Insert(new TextEditorCmd(PrintPrint,			nullptr, this), "print");
		cmdParser->Insert(new TextEditorCmd(SpoolPrint,			nullptr, this), "spool");
		cmdParser->Insert(new TextEditorCmd(Redo,				nullptr, this), "redo");
		cmdParser->Insert(new TextEditorCmd(showDocument,		nullptr, this), "show");
		cmdParser->Insert(new TextEditorCmd(AddLine,			nullptr, this), "add");
		cmdParser->Insert(new TextEditorCmd(RemoveLine,			nullptr, this), "remove");
		cmdParser->Insert(new TextEditorCmd(loadTextFileCmd,	nullptr, this), "load");
		cmdParser->Insert(new TextEditorCmd(GetLength,			nullptr, this), "length");
		cmdParser->Insert(new TextEditorCmd(GetLines,			nullptr, this), "lines");
		cmdParser->Insert(new TextEditorCmd(AddProcedure,		nullptr, this), "mkprocedure");
		cmdParser->Insert(new TextEditorCmd(DupStack,			nullptr, this), "duplicate");
		cmdParser->Insert(new TextEditorCmd(AddStack,			nullptr, this), "+");
		cmdParser->Insert(new TextEditorCmd(MulStack,			nullptr, this), "*");
		cmdParser->Insert(new TextEditorCmd(SubStack,			nullptr, this), "-");
		cmdParser->Insert(new TextEditorCmd(DivStack,			nullptr, this), "/");
		cmdParser->Insert(new TextEditorCmd(ModStack,			nullptr, this), "mod");
		cmdParser->Insert(new TextEditorCmd(ShowStack,			nullptr, this), "showstack");
	}

	auto resetRedoStack(){
		delete redoStack;
		redoStack = new TStack<TAction*>;
	}

	auto addTextToDocument(std::string* textToAdd, uint16_t lineNo) {
		undoStack->Push(new TAction(Etype::add, textToAdd, lineNo));
		resetRedoStack();
		document->InsertBefore(lineNo, textToAdd);
		//std::cout << "add " << *(std::string*)textToAdd->Content() << " to line " << lineNo << std::endl;
	};

	auto addTextToDocument(std::string* textToAdd) {
		//std::cout << "add " << textToAdd << " to end\n";
		undoStack->Push(new TAction(Etype::add, textToAdd, -1));
		resetRedoStack();
		document->Append(textToAdd);
	};

	auto LoadTextFile(std::string filename) {
		using namespace std;
		ifstream f(filename);
		string* s = new string();
		string* r;
		TAction* a;
		while (getline(f, *s)) {
			r = new string(*s);
			a = new TAction(Etype::add, r, -1);
			a->PreformOnDocument(document);
			undoStack->Push(a);
			s = new string();
		}
		delete s;
	};

	bool RunCmdLine(const char* p_i)
	{
		using namespace std;
		while (*p_i != 0) {
			if (*p_i == '"') {
				p_i++;
				const char* p_end = p_i;
				while (*p_end != '"') {
					p_end++;
					if (*p_end == 0) {
						cerr<<"Unterminated string!\n";
						return true;
					}
				}
				auto s = new string(p_i, p_end-p_i);
				auto e = new cmd_stack_t;
				e->type = 's';
				e->AsString = s;
				cmdStack->Push(e);
				p_i = p_end + 1;
			}

			else if ((INRANGE(*p_i, '0', '9')) || *p_i == '-') {
				const char* p_end = p_i + 1;
				while (INRANGE(*p_end, '0', '9')) {
					p_end++;
				}
				auto token = string(p_i, p_end - p_i);
				int number = std::stoi(token);
				auto e = new cmd_stack_t;
				e->type = 'i';
				e->AsInt = number;
				cmdStack->Push(e);
				p_i = p_end;
			}

			else if (*p_i <= ' ') {
				p_i++;
			}

			else {
				const char* p_end = strchr(p_i, ' ');
				if (p_end == nullptr) {
					p_end = strchr(p_i, 0);
				}
				string token = string(p_i, p_end - p_i);
				// Got AI to fix this because it's a complicated one.
				TextEditorCmd* cmd = this->cmdParser->Get(token.c_str());
				cmd->fun(*cmd);
				p_i = p_end;
			}
		}
		return true;
	}

	bool GetUserInput() {
		using namespace std;
		string token;
		string userInput;
		getline(cin, userInput);
		stringstream ss_userInput(userInput);
		const char* p_i = userInput.c_str();
		return RunCmdLine(p_i);
	};

public:
	auto main() {
		//LoadTextFile("C:/Users/Filip/Code/IKT203-portfolio/Assignment-01/readme.txt");
		std::cout<<CMAKE_CURRENT_SOURCE_DIR<<std::endl;
		LoadTextFile(std::string(CMAKE_CURRENT_SOURCE_DIR).append("/Option-1/readme.txt"));
		//LoadTextFile("/home/filip/Development/C/IKT203-portfolio/Assignment-01/readme.txt");
		RunCmdLine("show");
		while (GetUserInput());
	}
};

void Undo(TextEditorCmd& self) {
	if (self.text_editor->undoStack->IsEmpty()) {
		std::cerr << "Nothing to undo" << std::endl;
		return;
	}
	TAction* action = self.text_editor->undoStack->Pop();
	self.text_editor->redoStack->Push(action);

	action->SwapType();
	action->PreformOnDocument(self.text_editor->document);
}

void Redo(TextEditorCmd& self) {
	if (self.text_editor->redoStack->IsEmpty()) {
		std::cerr << "Nothing to redo" << std::endl;
		return;
	}
	TAction* action = self.text_editor->redoStack->Pop();
	self.text_editor->undoStack->Push(action);
	
	action->SwapType();
	action->PreformOnDocument(self.text_editor->document);
}

void loadTextFileCmd(TextEditorCmd& self) {
	if (self.text_editor->cmdStack->IsEmpty()) {
		std::cerr<<"Missing paramater!\n";
		return;
	}
	auto file = self.text_editor->cmdStack->Pop();
	if (file->type != 's') {
		std::cerr<<"Not string!\n";
		return;
	}
	self.text_editor->resetRedoStack();
	delete self.text_editor->document;
	self.text_editor->document = new TDLinkedList<std::string*>(true);
	self.text_editor->LoadTextFile(std::string(*file->AsString));
}

void showDocument(TextEditorCmd& self) {
	std::cout<<std::endl;
	TDLinkedListNode<std::string*>* a = self.text_editor->document->GetHead();
	uint16_t d = 0;
	do {
		std::string* b = a->GetContent();
		if (b != nullptr) {
			auto c = (std::string*)b;
			std::cout << d++ << " " << vt100::CHA(3) << " " << *c << std::endl;
		}
		a = a->GetNextElement();
	} while (a != nullptr);
}

void SpoolPrint(TextEditorCmd& self) {
	TDLinkedListNode<std::string*>* a = self.text_editor->document->GetHead();
	auto printDocumentCopy = new TDLinkedList<std::string*>;
	do {
		std::string* b = a->GetContent();
		if (b != nullptr) {
			printDocumentCopy->Append(new std::string(*b));
		}
		a = a->GetNextElement();
	} while (a != nullptr);
	self.text_editor->printQueue->Enqueue(printDocumentCopy);
}

void PrintPrint(TextEditorCmd& self) {
	auto printDocumentCopy = self.text_editor->printQueue->Dequeue();
	if (printDocumentCopy == nullptr) { return; }
	TDLinkedListNode<std::string*>* a = printDocumentCopy->GetHead()->GetNextElement();
	do {
		std::string* b = a->GetContent();
		if (b != nullptr) {
			auto c = (std::string*)b;
			std::cout << *c << std::endl;
		}
		a = a->GetNextElement();
	} while (a != nullptr);
	delete printDocumentCopy;
}

void AddLine(TextEditorCmd& self) {
	using namespace std;
	self.text_editor->resetRedoStack();
	int lineno;
	auto textToAddToDocument = new string();

	if (self.text_editor->cmdStack->IsEmpty()) {
		std::cerr<<"No parameter in stack!\n";
		return;
	}
	auto command = self.text_editor->cmdStack->Pop();
	if (command->type != 'i') {
		std::cerr<<"Parameter in stack is wrong type ("<<command->type<<")!\n";
		return;
	}
	lineno = command->AsInt;

	getline(cin, *(std::string*)textToAddToDocument);

	auto action = new TAction(Etype::add, textToAddToDocument, lineno);
	action->PreformOnDocument(self.text_editor->document);
	self.text_editor->undoStack->Push(action);
}

void RemoveLine(TextEditorCmd& self) {
	if (self.text_editor->cmdStack->IsEmpty()) {
		std::cerr<<"No parameter in stack!\n";
		return;
	}
	auto command = self.text_editor->cmdStack->Pop();
	if (command->type != 'i') {
		std::cerr<<"Parameter in stack is wrong type ("<<command->type<<")!\n";
		return;
	}
	int lineno = command->AsInt;
	self.text_editor->resetRedoStack();
	TAction* action = nullptr;
	action = new TAction(Etype::remove, nullptr, lineno);
	action->PreformOnDocument(self.text_editor->document);
	self.text_editor->undoStack->Push(action);
}

void GetLength(TextEditorCmd& self) {
	unsigned int len = self.text_editor->document->Length();
	auto stack = new cmd_stack_t;
	stack->type = 'i';
	stack->AsInt = len;
	self.text_editor->cmdStack->Push(stack);
}

void GetLines(TextEditorCmd& self) {
	if (self.text_editor->cmdStack->IsEmpty()){
		std::cerr<<"Missing parameter!\n";
		return;
	}
	auto end = self.text_editor->cmdStack->Pop();
	if (self.text_editor->cmdStack->IsEmpty()){
		std::cerr<<"Missing parameter!\n";
		return;
	}
	auto start = self.text_editor->cmdStack->Pop();

	if (end->type != 'i') {
		std::cerr<<"Wrong parameter type!\n";
		return;
	}
	if (start->type != 'i') {
		std::cerr<<"Wrong parameter type!\n";
		return;
	}

	int len = end->AsInt - start->AsInt;
	int i = start->AsInt;
	auto a = self.text_editor->document->GetNodeAtIndex(start->AsInt);
	while (i < end->AsInt) {
		std::string* c = a->GetContent();
		std::cout << i++ << " " << vt100::CHA(3) << " " << *c << std::endl;
		a = a->GetNextElement();
	}
	delete end, start;
}

void AddProcedure(TextEditorCmd& self)
{
	if (self.text_editor->cmdStack->IsEmpty()){
		std::cerr<<"Missing parameter!\n";
		return;
	}
	auto cmd_line = self.text_editor->cmdStack->Pop();
	if (self.text_editor->cmdStack->IsEmpty()){
		std::cerr<<"Missing parameter!\n";
		return;
	}
	auto name = self.text_editor->cmdStack->Pop();

	if (cmd_line->type != 's') {
		std::cerr<<"Wrong parameter type!\n";
		return;
	}
	if (name->type != 's') {
		std::cerr<<"Wrong parameter type!\n";
		return;
	}

	self.text_editor->cmdParser->Insert(new TextEditorCmd(RunProcedure, (void*)cmd_line->AsString->c_str(), self.text_editor), name->AsString->c_str());
	// cmd_stack_t does not have deep delete so the std::string pointer is not followed and deleted.
	delete cmd_line;
	delete name;
}

void RunProcedure(TextEditorCmd& self)
{
	self.text_editor->RunCmdLine((char*)self.data);
}

void DupStack(TextEditorCmd& self)
{
	if (self.text_editor->cmdStack->IsEmpty())
	{
		std::cerr<<"Nothing to duplicate!\n";
	}
	cmd_stack_t* original = self.text_editor->cmdStack->Peek();
	auto copy =  new cmd_stack_t;
	copy->type = original->type;
	if (copy->type == 'i')
	{
		copy->AsInt = original->AsInt;
	}
	else if (copy->type == 's')
	{
		copy->AsString = new std::string(*original->AsString);
	}
	else
	{
		delete copy;
		throw std::logic_error("duplicate has not implemented support for this datatype!\n");
	}
	self.text_editor->cmdStack->Push(copy);
}

void ShowStack(TextEditorCmd& self)
{
	std::cout<<"( ";
	for (auto& e : *(self.text_editor->cmdStack))
	{
		if (e->type == 'i')
			std::cout<<e->AsInt<<" ";
		else if (e->type == 's')
			std::cout<<'"'<<*e->AsString<<"\" ";
	}
	std::cout<<")\n";
}

#define MATH(f_name, op) void f_name(TextEditorCmd& self) \
{ \
	if (self.text_editor->cmdStack->IsEmpty()) { std::cerr<<"Stack is empty!\n"; return; } \
	cmd_stack_t* a = self.text_editor->cmdStack->Pop(); \
	if (self.text_editor->cmdStack->IsEmpty()) { std::cerr<<"Stack is empty!\n"; return; } \
	cmd_stack_t* b = self.text_editor->cmdStack->Pop(); \
	if (a->type != 'i' || b->type != 'i') { std::cerr<<"Not an int!\n"; delete a; delete b; return; } \
	auto result = new cmd_stack_t; \
	result->type = 'i'; \
	result->AsInt = b->AsInt op a->AsInt; \
	self.text_editor->cmdStack->Push(result); \
	delete a; delete b; \
} \

MATH(AddStack, +);
MATH(SubStack, -);
MATH(MulStack, *);
MATH(ModStack, %);
MATH(DivStack, /);

int RunApp(int argc, char* argv[]) {
	// Implement the Console Text Editor application logic here
	auto textEditor = new TextEditor;
	textEditor->main();
	delete textEditor;
	return 0;
}
