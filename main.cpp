#include <bits/stdc++.h>
#include "./filesystem.h"
using namespace std;

int main()
{
    Folder *root = new Folder("root");
    root->add(new File("file1.txt", 1));
    root->add(new File("file2.txt", 1));

    Folder *docs = new Folder("docs");
    docs->add(new File("resume.pdf", 1));
    docs->add(new File("notes.txt", 1));
    root->add(docs);

    Folder *images = new Folder("images");
    images->add(new File("photo.jpg", 1));
    root->add(images);
    root->openAll();
    FileSystem *cwd = root->cd("docs");
    if (cwd != nullptr)
    {
        cwd->ls();
    }
    else
    {
        cout << "\n Could not cd into docs \n";
    }

    cout << root->getSize();
    delete root;
    return 0;
}