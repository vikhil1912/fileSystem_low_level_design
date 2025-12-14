#include <bits/stdc++.h>
using namespace std;

class FileSystem
{
public:
    virtual void ls(int spaces = 0) = 0;
    virtual void openAll(int spaces = 0) = 0;
    virtual int getSize() = 0;
    virtual string getName() = 0;
    virtual bool isFolder() = 0;
};

class File : public FileSystem
{
    string name;
    int size;

public:
    File(const string &n, int s)
    {
        name = n;
        size = s;
    }
    string getName() override { return name; }
    void setName(string name_) { name = name_; }
    int getSize() override { return size; }
    void setSize(int size_) { size = size_; }
    void ls(int spaces = 0) override
    {
        cout << string(spaces, ' ') << name << endl;
    }
    void openAll(int spaces = 0) override
    {
        cout << string(spaces, ' ') << name << endl;
    }
    bool isFolder() override
    {
        return false;
    }
};

class Folder : public FileSystem
{
    string name;
    vector<FileSystem *> children;

public:
    Folder(const string &n)
    {
        name = n;
    }
    string getName() override { return name; }
    void setName(string name_) { name = name_; }
    bool isFolder() override
    {
        return true;
    }
    void add(FileSystem *filesystem)
    {
        children.push_back(filesystem);
    }
    void ls(int spaces = 0) override
    {
        for (auto child : children)
        {
            if (child->isFolder())
                cout << string(spaces, ' ') << "+" << child->getName() << endl;
            else
                child->ls(spaces);
        }
    }
    void openAll(int spaces = 0) override
    {
        for (auto child : children)
        {
            if (child->isFolder())
            {
                cout << string(spaces, ' ') << "+" << child->getName() << endl;
                child->openAll(spaces + 4);
            }
            else
                child->ls(spaces);
        }
    }
    int getSize() override
    {
        int total_size = 0;
        for (auto child : children)
        {
            if (child->isFolder())
                total_size += child->getSize();
            else
                total_size += child->getSize();
        }
        return total_size;
    }
    FileSystem *cd(string name)
    {
        for (auto child : children)
        {
            if (child->isFolder() && child->getName() == name)
                return child;
        }
        return nullptr;
    }
};