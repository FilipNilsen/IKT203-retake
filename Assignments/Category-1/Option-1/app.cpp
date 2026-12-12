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
#include "TextEditor.hpp"


// The 
//   Option/1
//     from Address Spcae
//  Text editing program

int RunApp(int argc, char* argv[]) {
	// Implement the Console Text Editor application logic here
	auto textEditor = new TextEditor;
	textEditor->main();
	delete textEditor;
	return 0;
}
