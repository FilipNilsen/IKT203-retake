// option1.h : Option 2 (Advanced): Console Music Player.
#pragma once
#include <string>

class TextEditor;

int RunApp(int argc, char* argv[]);

typedef struct {
	char type;
	union {
		int AsInt;
		std::string* AsString;
	};
} cmd_stack_t;

class TextEditorCmd
{
	public: void(*fun)(TextEditorCmd&);
	public: void* data;
	public: TextEditor* text_editor;
	public: TextEditorCmd(void(*_fun)(TextEditorCmd&), void* _data, TextEditor* _text_editor)
		: text_editor(_text_editor), data(_data), fun(_fun) {}
};

void Undo(TextEditorCmd& self);
void Redo(TextEditorCmd& self);
void loadTextFileCmd(TextEditorCmd& self);
void showDocument(TextEditorCmd& self);
void SpoolPrint(TextEditorCmd& self);
void PrintPrint(TextEditorCmd& self);
void AddLine(TextEditorCmd& self);
void RemoveLine(TextEditorCmd& self);
void GetLength(TextEditorCmd& self);
void GetLines(TextEditorCmd& self);
void AddProcedure(TextEditorCmd& self);
void RunProcedure(TextEditorCmd& self);
void AddStack(TextEditorCmd& self);
void SubStack(TextEditorCmd& self);
void MulStack(TextEditorCmd& self);
void ModStack(TextEditorCmd& self);
void DivStack(TextEditorCmd& self);
void DupStack(TextEditorCmd& self);
void ShowStack(TextEditorCmd& self);