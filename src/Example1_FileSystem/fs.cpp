// Name: Ngô Huy Mạnh Tùng - Student ID: 25120152
#include "fs.h"

#include <ostream>

namespace {
void printIndent(std::ostream& os, int indent) {
    for (int i = 0; i < indent; ++i) {
        os << "  ";
    }
}

int sumItemSizes(const std::vector<FSItem*>& items) {
    int totalSize = 0;
    for (const FSItem* item : items) {
        totalSize += item->getSize();
    }
    return totalSize;
}

void clearItems(std::vector<FSItem*>& items) {
    for (FSItem* item : items) {
        delete item;
    }
    items.clear();
}
} 

FSItem::FSItem(const std::string& name) : name_(name) {}

std::string FSItem::getName() const {
    return name_;
}

Disk::Disk(const std::string& name, int capacity)
    : FSItem(name), capacity_(capacity) {}

Disk::~Disk() {
    clearItems(listItem);
}

int Disk::getCapacity() const {
    return capacity_;
}

int Disk::getSize() const {
    return sumItemSizes(listItem);
}

int Disk::getFreeSpace() const {
    return capacity_ - getSize();
}

void Disk::addItem(FSItem* item) {
    if (item != nullptr) {
        listItem.push_back(item);
    }
}

void Disk::print(std::ostream& os, int indent) const {
    printIndent(os, indent);
    os << "[Disk] " << getName()
       << " (Used: " << getSize() << "/" << capacity_
       << " KB, Free: " << getFreeSpace() << " KB)\n";
    for (const FSItem* item : listItem) {
        item->print(os, indent + 1);
    }
}

Folder::Folder(const std::string& name) : FSItem(name) {}

Folder::~Folder() {
    clearItems(listItem);
}

int Folder::getSize() const {
    return sumItemSizes(listItem);
}

void Folder::addItem(FSItem* item) {
    if (item != nullptr) {
        listItem.push_back(item);
    }
}

void Folder::print(std::ostream& os, int indent) const {
    printIndent(os, indent);
    os << "[Folder] " << getName() << " (" << getSize() << " KB)\n";
    for (const FSItem* item : listItem) {
        item->print(os, indent + 1);
    }
}

File::File(const std::string& name, int size, const std::string& type)
    : FSItem(name), size_(size), type_(type) {}

int File::getSize() const {
    return size_;
}

std::string File::getType() const {
    return type_;
}

void File::print(std::ostream& os, int indent) const {
    printIndent(os, indent);
    os << "[File] " << getName() << " (" << type_ << ", " << size_ << " KB)\n";
}

Shortcut::Shortcut(const std::string& name, const FSItem* source)
    : FSItem(name), source_(source) {}

int Shortcut::getSize() const {
    return kShortcutSizeKB;
}

const FSItem* Shortcut::getSource() const {
    return source_;
}

void Shortcut::print(std::ostream& os, int indent) const {
    printIndent(os, indent);
    os << "[Shortcut] " << getName() << " -> "
       << (source_ != nullptr ? source_->getName() : "null")
       << " (" << getSize() << " KB)\n";
}

FS::~FS() {
    for (Disk* disk : listDisk) {
        delete disk;
    }
    listDisk.clear();
}

void FS::addDisk(Disk* disk) {
    if (disk != nullptr) {
        listDisk.push_back(disk);
    }
}

void FS::printFolderTree(std::ostream& os) const {
    for (const Disk* disk : listDisk) {
        disk->print(os, 0);
    }
}
