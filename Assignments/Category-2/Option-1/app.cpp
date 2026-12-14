// Option 1 (Standard): Console Text Editor.
//

#include <iostream>
#include <string>
#include <cstring>
#include <cstdlib>
#include "./app.h"
#include <ctime>
#include "StructureReader.h"

// using namespace std;
// typedef std::string string;
using std::string;
using std::cout;
using std::endl;
using std::cin;

/// @brief Last year we thought that we could use std::vector. So to fix this this year I made a 
/// reimplementation, to replace the std one.
/// @tparam T 
template <typename T>
class vector {
	private: T* data = nullptr;
	private: size_t _size = 0;
	private: size_t max_size = 0;
        private: bool ownsData = true;
        public: void OwnsData(bool flag) { ownsData = flag; }
	public: const size_t size() const {return _size;}
	public: T& operator[](int i) {
		if (i >= size()) {
			throw std::out_of_range("");
		}
		if (i < 0 ) {
			throw std::out_of_range("");
		}
		return data[i];
	}
	public: const T& operator[](int i) const {
		if (i >= size()) {
			throw std::out_of_range("");
		}
		if (i < 0 ) {
			throw std::out_of_range("");
		}
		return data[i];
	}
	public: void push_back(T new_item) {
		if (size() >= max_size) {
			size_t new_size = 2 * max_size;
			if (new_size == 0) new_size = 1;
			T* new_data = (T*)malloc(new_size * sizeof(T));
			if (new_data == nullptr) {
				throw std::runtime_error("No more memory left!");
			}
			memset(new_data, 0, new_size * sizeof(T));
			memcpy(new_data, data, max_size * sizeof(T));
			free(data);
			data = new_data;
			max_size = new_size;
		}
		data[_size++] = new_item;
	}
        public: ~vector() {
                if (ownsData) {
                        _size = 0;
                        max_size = 0;
                        free(data);
                        data = nullptr;
                }
        }
};

void swap(void* a, void* b) {
	void* c = a;
	a = b;
	b = c;
}

enum class EStatus{
        GUEST,
        EMPLOYEE
};

struct TPerson {
        string firstName;
        string lastName;
        EStatus status;
        int cabinSize;

        TPerson(const string& fName, const string& lName, EStatus stat, int cabin)
                        : firstName(fName), lastName(lName), status(stat), cabinSize(cabin) {}
};
// DoublyLinkedlist node and lists
template<typename T>
struct DLLNode {
        T data;
        DLLNode<T>* next;
        DLLNode<T>* prev;

        DLLNode(T d) : data(d), next(nullptr), prev(nullptr) {}
};

template<typename T>
class DoublyLinkedList {
private:
        DLLNode<T>* head;
        DLLNode<T>* tail;
        int size;

public:
        DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}

        ~DoublyLinkedList() {
                DLLNode<T>* current = head;
                while (current) {
                        DLLNode<T>* next = current->next;
                        delete current -> data;
                        delete current;
                        current = next;
                }
        }

        void append(T data) {
                DLLNode<T>* newNode = new DLLNode<T>(data);
                if (!head) {
                        head = tail = newNode;
                }
                else {
                        tail->next = newNode;
                        newNode -> prev = tail;
                        tail = newNode;
                }
                size++;
        }

        int getSize() const {return size;}
        DLLNode<T>* getHead() const {return head;}
        void setHead(DLLNode<T>* h) {head = h;}
        DLLNode<T>* getTail() const {return tail;}
        void setTail(DLLNode<T>* t) {tail = t;}

        void display() const {
                DLLNode<T>* current = head;
                while (current) {
                        TPerson* p = current->data;
                        cout << p-> firstName << ", "<< p-> lastName
                        << " (" << ( p-> status == EStatus::GUEST ? "Guest" : "EMPLOYEE")
                        << ", Cabin: " << p-> cabinSize << ")" << endl;
                        current = current->next;
                }
        }
};


bool compareName(TPerson* a, TPerson* b) {
        if (a -> lastName != b -> lastName)
                return a-> lastName < b-> lastName;
        return a-> firstName < b-> firstName;
}

bool compareCabin(TPerson* a, TPerson* b) {
        if (a->cabinSize != b->cabinSize)
                return a->cabinSize < b->cabinSize;
        return a-> lastName < b-> lastName;
}

template<typename T>
class MergeSort {
public:
        static void sort(DoublyLinkedList<T>* list, bool (*compare)(T, T)) {
                if (!list || list-> getSize() <= 1) return;

                DLLNode<T>* sorted = mergeSort(list->getHead(), compare);

                list->setHead(sorted);
                DLLNode<T>* current = sorted;
                while (current -> next) {
                        current = current -> next;
                }
                list->setTail(current);
        }

private:
        static DLLNode<T>* mergeSort(DLLNode<T>* head, bool (*compare)(T, T)) {
                if (!head || !head->next) return head;

                DLLNode<T>* mid = getMiddle(head);
                DLLNode<T>* left = head;
                DLLNode<T>* right = mid->next;

                mid -> next = nullptr;
                if (right) right->prev = nullptr;

                left = mergeSort(left, compare);
                right = mergeSort(right, compare);

                return merge(left, right, compare);
        }

        static DLLNode<T>* getMiddle(DLLNode<T>* head) {
                if (!head) return head;

                DLLNode<T>* slow = head;
                DLLNode<T>* fast = head->next;

                while (fast && fast -> next) {
                        slow = slow -> next;
                        fast = fast -> next -> next;
                }

                return slow;
        }

        static DLLNode<T>* merge(DLLNode<T>* left, DLLNode<T>* right, bool (*compare)(T, T)) {
                if (!left) return right;
                if (!right) return left;

                DLLNode<T>* result = nullptr;

                if (compare(left -> data, right -> data)) {
                        result = left;
                        result -> next = merge(left -> next, right, compare);
                        if (result -> next) result -> next -> prev = result;
                        result -> prev = nullptr;
                } else {
                        result = right;
                        result -> next = merge(left, right -> next, compare);
                        if (result -> next) result -> next -> prev = result;
                        result -> prev = nullptr;
                }

                return result;
        }
};



class Quicksort {
public:
        static void sort(vector<TPerson*>& arr, bool (*compare)(TPerson*, TPerson*)) {
                if (arr.size() <= 1) return;
                quickSort(arr, 0, arr.size() - 1, compare);
        }

private:
        static void quickSort(vector<TPerson*>& arr, int low, int high, bool (*compare)(TPerson*, TPerson*)) {
                if (low < high) {
                        int pi = partition(arr, low, high, compare);
                        quickSort(arr, low, pi - 1, compare);
                        quickSort(arr, pi + 1, high, compare);
                }
        }

        static int partition(vector<TPerson*>& arr, int low, int high, bool (*compare)(TPerson*, TPerson*)) {
                TPerson* pivot = arr[high];
                int i = low -1;

                for (int j = low; j < high; j++) {
                        if (compare(arr[j], pivot)) {
                                i++;
                                swap(arr[i], arr[j]);
                        }
                }
                swap(arr[i + 1], arr[high]);
                return i + 1;
        }
};

class BinarySearch {
public:
        static int search(const vector<TPerson*>& arr, const string& lastName, const string& firstName) {
                int left = 0;
                int right = arr.size() - 1;

                while (left <= right) {
                        int mid = left + (right - left) / 2;
                        TPerson* midPerson = arr[mid];

                        if (midPerson -> lastName == lastName) {
                                if (midPerson -> firstName == firstName) {
                                        return mid;
                                } else if (midPerson -> firstName < firstName) {
                                        left = mid + 1;
                                } else {
                                        right = mid - 1;
                                }
                        } else if (midPerson -> lastName < lastName) {
                                left = mid + 1;
                        } else {
                                right = mid - 1;
                        }
                }

                return -1;
        }
};

DoublyLinkedList<TPerson*> guestList;
DoublyLinkedList<TPerson*> employeeList;

/**
 * @brief Callback function to process one name.
 */
static bool NameReadCallback(const int aIndex, const int aTotalCount, const string& aFirstName, const string& aLastName)
{
        // EStatus status = (aIndex < 1500) ? EStatus::EMPLOYEE : EStatus::GUEST;
        EStatus status = (aIndex < 9) ? EStatus::EMPLOYEE : EStatus::GUEST;

        int cabinSize = (rand() % 4) + 1;

        TPerson* person = new TPerson(aFirstName, aLastName, status, cabinSize);

        if (status == EStatus::EMPLOYEE) {
                employeeList.append(person);
        } else {
                guestList.append(person);
        }


        cout << "Reading Name " << (aIndex + 1) << " of " << aTotalCount << ": "
                << aFirstName << " " << aLastName << "\n";

        // We only want to read 10 names (index 0 through 9)
        // Return false when aIndex is 9 to stop the loop after this one.
        return (aIndex < 19);
}


int RunApp(int argc, char* argv[]) {
        srand(time(nullptr));

        cout <<"Loading personel data..." << endl;
        // Path to the names data file
        //string filename = "F:\\IKT203\\VisualStudio\\DATA\\random_names.txt";
        // string filename = string(CMAKE_CURRENT_SOURCE_DIR).append("/Assignment-02/random_names.txt");
        ReadNamesFromFile(NameReadCallback);

        cout << "Reading first 10 names from file: " <<  "\n\n";

        cout <<"Merge sorting lists alphabetically..."<<endl;
        MergeSort<TPerson*>::sort(&employeeList, compareName);
        MergeSort<TPerson*>::sort(&guestList, compareName);
        cout<<"First 10 employees:"<< endl;
        DLLNode<TPerson*>* current = employeeList.getHead();
        for (int i = 0; i < 10 && current; i++) {
                TPerson* p = current -> data;
                cout << i + 1 << ". " << p->lastName << ", " << p->firstName << endl;
                current = current->next;
        }

        cout << "First 10 guests:"<<endl;
        current = guestList.getHead();
        for (int i = 0; i < 10 && current; i++) {
                TPerson* p = current -> data;
                cout << i + 1 << ". " << p->lastName << ", " << p->firstName
                << " (Cabin: " << p-> cabinSize << ")" << endl;
                current = current->next;
        }

        cout << "Convert Guest list to array and Quick sorting Guests array by cabinsize and last name..."<< endl;
        vector<TPerson*> guestArray;
        current = guestList.getHead();
        while (current) {
                guestArray.push_back(current->data);
                current = current->next;
        }

        Quicksort::sort(guestArray, compareCabin);
        cout <<"first 10 Guests sorted array:"<< endl;
        for (int i = 0; i < 10 && guestArray.size(); i++) {
                TPerson* p = guestArray[i];
                cout << i + 1 << ". Cabin " << p -> cabinSize  << ": "
                << p -> lastName << ", " << p -> firstName << endl;
        }

        cout << "Passenger Lookup" << endl;

        vector<TPerson*> searchArray;
        current = guestList.getHead();
        while (current) {
                searchArray.push_back(current->data);
                current = current->next;
        }

        cout <<"Enter passanger first name: ";
        string searchFirst;
        getline(cin, searchFirst);

        cout <<"Enter passanger last name: ";
        string searchLast;
        getline(cin, searchLast);

        int index = BinarySearch::search(searchArray, searchFirst, searchLast);

        if (index != -1) {
                TPerson* found = searchArray[index];
                cout << "Passenger found: " << found -> firstName << " " << found -> lastName << endl;
                cout << "Status: Guest" << endl;
                cout << "Cabin size: " << found -> cabinSize << endl;
        } else {
                cout << "Passenger not found in guest list." << endl;
        }
        cout << "\nFinished reading names." << endl;

        return 0;
}

//int main() {
        //RunApp();
//}

// int RunApp(int argc, char* argv[]) {
// 	return 0;
// }