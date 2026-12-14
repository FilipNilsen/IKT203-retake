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

class TextEditor {
	// It is not possible to encapsulate anything because we use external function.
	// YES, we could use friend functions, but that adds so much boilerplate!
	public:
	TDLinkedList<std::string*>* document = new TDLinkedList<std::string*>(true);
	TStack<TAction*>* undoStack = new TStack<TAction*>();
	TStack<TAction*>* redoStack = new TStack<TAction*>();
	TQueue<TDLinkedList<std::string*>*>* printQueue = new TQueue<TDLinkedList<std::string*>*>;
	TStack<cmd_stack_t*>* cmdStack = new TStack<cmd_stack_t*>();
	TStringSearch<TextEditorCmd*>* cmdParser = new TStringSearch<TextEditorCmd*>();

	TextEditor() {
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
			if (*p_i == '<') {
				int str_count = 1;
				p_i++; // Move past the opening '<'
				const char* p_end = p_i; // Start checking right at the first inner character
				
				while (str_count > 0) {
					if (*p_end == 0) {
						cerr << "Unterminated string!\n";
						return true;
					}
					else if (*p_end == '<') {
						++str_count;
					}
					else if (*p_end == '>') {
						--str_count;
					}
					p_end++;
				}
				
				// p_end is now 1 char past the matching '>', so length is (p_end - p_i - 1)
				auto s = new string(p_i, p_end - p_i - 1);
				auto e = new cmd_stack_t;
				e->type = 's';
				e->AsString = s;
				cmdStack->Push(e);
				
				p_i = p_end; // Already points to the next character after '>'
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
	}

	void main() {
		//LoadTextFile("C:/Users/Filip/Code/IKT203-portfolio/Assignment-01/readme.txt");
		std::cout<<CMAKE_CURRENT_SOURCE_DIR<<std::endl;
		LoadTextFile(std::string(CMAKE_CURRENT_SOURCE_DIR).append("/Option-1/readme.txt"));
		//LoadTextFile("/home/filip/Development/C/IKT203-portfolio/Assignment-01/readme.txt");
		RunCmdLine("show");
		while (GetUserInput());
	}
};
