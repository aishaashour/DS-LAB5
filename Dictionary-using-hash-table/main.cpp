#include <iostream>
#include <string>

using namespace std;
// Lab 5 Dictionary using hash table

class Node
{
public:
    string key;
    string value;
    Node* next;
    Node(string k, string val)
    {
        this->key = k;
        this->value = val;
        next = NULL;
    }
};

class Dict
{
    int Size;
    Node ** table;
public:
    Dict()
    {
        this->Size = 10;
        table = new Node*[Size];
        for(int i=0;i<Size; i++)
        {
            table[i] = NULL;
        }

    }
    Dict(int s)
    {
        this->Size = s;
        table = new Node*[Size];
        for(int i=0;i<Size; i++)
        {
            table[i] = NULL;
        }
    }

    int hashFunction(string key)
    {
        unsigned long int hashValue = 0;
        for(int i=0;i<key.size();i++)
        {
            hashValue = hashValue*31+key[i];
        }
        return hashValue%Size;
    }

    void Insert(string key, string value)
    {
        int index = hashFunction(key);
        // check if key already exits update the value
        Node* current = table[index];
        while(current!=NULL)
        {
            if(current->key == key)
            {
                current->value = value;
                return;
            }
            current = current->next;
        }

        Node* newNode = new Node(key, value);
        newNode->next = table[index];
        table[index] = newNode;
    }

    string Search(string key)
    {
        int index = hashFunction(key);
        Node* current = table[index];
        while(current != NULL)
        {
            if(current->key == key)
            {
                return current->value;
            }
            current = current->next;
        }
        return "Key not found";
    }

    void display()
    {
        for(int i=0;i<Size; i++)
        {
            Node * current = table[i];
            cout<<"index "<<i<<" : ";
            while(current != NULL)
            {
                cout<<current->key<<" : "<<current->value<<" , ";
                current = current->next;
            }
            cout<<endl;
        }
    }
    ~Dict()
    {
        for(int i=0;i<Size; i++)
        {
            Node * current = table[i];
            while(current != NULL)
            {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
            cout<<endl;
        }
        delete[] table;
    }
};


int main()
{
    Dict a;
    cout<<a.hashFunction("abc")<<endl;
    cout<<a.hashFunction("cab")<<endl;
    cout<<a.hashFunction("bac")<<endl;
    cout<<a.hashFunction("aaa")<<endl;
    cout<<endl;

    a.Insert("name", "Aisha");
    a.Insert("age", "21");
    a.Insert("abc", "Ali");
    a.Insert("bac", "Mark");

    cout<<a.Search("name")<<endl; // Aisha
    cout<<a.Search("age")<<endl;  // 21
    cout<<a.Search("abc")<<endl;  // Ali
    cout<<a.Search("bac")<<endl;  // Mark
    cout<<endl;

    a.Insert("age","67");
    a.Insert("abc", "Mina");
    cout<<endl;
    cout<<a.Search("name")<<endl; // Aisha
    cout<<a.Search("age")<<endl;  // 67
    cout<<a.Search("abc")<<endl;  // Mina
    cout<<a.Search("bac")<<endl;  // Mark
    cout<<a.Search("ba")<<endl;  // Key not found
    cout<<"\n------------------------\n";
    a.display();
    return 0;
}
