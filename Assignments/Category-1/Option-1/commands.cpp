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
#include "TextEditor.hpp"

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
			std::cout<<'<'<<*e->AsString<<"> ";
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