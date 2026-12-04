// Name: Ngô Huy Mạnh Tùng - Student ID: 25120152
#pragma once

#include <iosfwd>
#include <string>
#include <vector>

class FSItem {
public:
    explicit FSItem(const std::string& name);
    virtual ~FSItem() = default;

    std::string getName() const;
    virtual int getSize() const = 0;
    virtual void print(std::ostream& os, int indent = 0) const = 0;

private:
    std::string name_;
};

class Disk : public FSItem {
public:
    Disk(const std::string& name, int capacity);
    Disk(const Disk&) = delete;
    Disk& operator=(const Disk&) = delete;
    ~Disk() override;

    int getCapacity() const;
    int getFreeSpace() const;
    int getSize() const override;
    void addItem(FSItem* item);
    void print(std::ostream& os, int indent = 0) const override;

private:
    int capacity_;
    std::vector<FSItem*> listItem;
};

class Folder : public FSItem {
public:
    explicit Folder(const std::string& name);
    Folder(const Folder&) = delete;
    Folder& operator=(const Folder&) = delete;
    ~Folder() override;

    int getSize() const override;
    void addItem(FSItem* item);
    void print(std::ostream& os, int indent = 0) const override;

private:
    std::vector<FSItem*> listItem;
};

class File : public FSItem {
public:
    File(const std::string& name, int size, const std::string& type);

    int getSize() const override;
    std::string getType() const;
    void print(std::ostream& os, int indent = 0) const override;

private:
    int size_;
    std::string type_;
};

class Shortcut : public FSItem {
public:
    Shortcut(const std::string& name, const FSItem* source);

    int getSize() const override;
    const FSItem* getSource() const;
    void print(std::ostream& os, int indent = 0) const override;

private:
    const FSItem* source_;
    static constexpr int kShortcutSizeKB = 1;
};

class FS {
public:
    FS() = default;
    FS(const FS&) = delete;
    FS& operator=(const FS&) = delete;
    ~FS();

    void addDisk(Disk* disk);
    void printFolderTree(std::ostream& os) const;

private:
    std::vector<Disk*> listDisk;
};
