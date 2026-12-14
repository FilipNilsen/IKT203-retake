#pragma once
#include <stdexcept>

#define STRING_SEARCH_SIZE ('~'-' ' + 1)

template <typename T>
class TStringSearch;

template <typename T>
class TStringSearchNode {
    friend TStringSearch<T>;
    private: TStringSearchNode* data[STRING_SEARCH_SIZE] = {0}; //!< ASCII printable range long array of T.
    private: T end = nullptr;
    public: T fallback = nullptr;

    private: TStringSearchNode() {}

    private: bool InRange(char c) {
        if (c == 0) {
            return true;
        }
        else if (c < ' ' || c > '~') {
            throw std::out_of_range("");
            return false;
        }
        else {
            return true;
        }
    }

    public: T Get(const char* p_c) {
        InRange(*p_c);
        if (*p_c == 0) {
            if (end == nullptr) {
                for (auto& e: data) {
                    if (e != nullptr) {
                        return e->Get(p_c);
                    }
                }
                throw std::out_of_range("");
            }
            return end;
        }
        else {
            char c = *p_c;
            c -= ' ';
            p_c++;
            if (data[c] == nullptr) {
                throw std::out_of_range("");
            }
            return data[c]->Get(p_c);
        }
    }

    public: void Insert(T end, const char* p_c) {
        InRange(*p_c);
        if (*p_c == 0) {
            this->end = end;
        }
        else {
            char c = *p_c;
            c -= ' ';
            if (data[c] == nullptr) {
                data[c] = new TStringSearchNode();
            }
            p_c++;
            data[c]->Insert(end, p_c);
        }
    }

    public: ~TStringSearchNode() {
        for (size_t i = 0; i < STRING_SEARCH_SIZE; ++i) {
            if (data[i] != nullptr) {
                delete data[i];
            }
        }
    }
};

template <typename T>
class TStringSearch {
    private: TStringSearchNode<T>* root;
    public: TStringSearch() {
        root = new TStringSearchNode<T>();
    }
    public: T Get(const char* p_c) {
        return root->Get(p_c);
    }
    public: void Insert(T end, const char* p_c) {
        root->Insert(end, p_c);
    }
    public: ~TStringSearch() {
        delete root;
    }
};