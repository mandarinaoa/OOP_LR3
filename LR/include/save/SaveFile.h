#pragma once
#include "SaveData.h"
#include <string>
#include <istream>
#include <ostream>


class SaveFile{
    std::string filename;
    int readNumber(std::istream& stream) const;
    Coordinates readCoordinates(std::istream& stream) const;
    void readWord(std::istream& stream, const std::string& expected) const;
    void writeRobot (std::ostream& stream, const SaveRobot& robot) const;
    SaveRobot readRobot (std::istream& stream) const;
public:
    SaveFile(const std::string& filename = "save.txt");
    void write(const SaveData& data) const;
    SaveData read() const;
};