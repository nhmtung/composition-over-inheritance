// Name: Ngô Huy Mạnh Tùng - Student ID: 25120152
#include "fs.h"

#include <cassert>
#include <iostream>

int main() {
    std::cout << "Name: Ngo Huy Manh Tung - Student ID: 25120152\n\n";
    FS fs;

    Disk* diskC = new Disk("C:", 1024);

    Folder* docs = new Folder("Documents");
    Folder* subFolder = new Folder("OOP");
    Folder* emptyFolder = new Folder("Empty");

    File* report = new File("report.txt", 120, "text");
    File* notes = new File("notes.txt", 30, "text");
    File* app = new File("app.exe", 350, "binary");

    Shortcut* shortcutInFolder = new Shortcut("app.lnk", app);
    Shortcut* shortcutToReport = new Shortcut("report.lnk", report);
    Shortcut* shortcutToDocs = new Shortcut("docs.lnk", docs);
    Shortcut* brokenShortcut = new Shortcut("broken.lnk", nullptr);

    subFolder->addItem(notes);
    subFolder->addItem(shortcutInFolder);

    docs->addItem(report);
    docs->addItem(subFolder);
    docs->addItem(emptyFolder);

    diskC->addItem(docs);
    diskC->addItem(app);
    diskC->addItem(shortcutToReport);
    diskC->addItem(shortcutToDocs);
    diskC->addItem(brokenShortcut);
    diskC->addItem(nullptr);  

    Disk* diskD = new Disk("D:", 2048);

    fs.addDisk(diskC);
    fs.addDisk(diskD);
    fs.addDisk(nullptr);

    assert(emptyFolder->getSize() == 0);
    assert(subFolder->getSize() == 31); 
    assert(docs->getSize() == 151);      
    assert(app->getType() == "binary");
    assert(report->getType() == "text");
    assert(shortcutToDocs->getSource() == docs);
    assert(shortcutToDocs->getSize() == 1);

    assert(diskC->getSize() == 504);       
    assert(diskC->getFreeSpace() == 520);  
    assert(diskD->getSize() == 0);
    assert(diskD->getFreeSpace() == 2048);

    fs.printFolderTree(std::cout);
    std::cout << "\nAll assertions passed!\n";

    return 0;
}
