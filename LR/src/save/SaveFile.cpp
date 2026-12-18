#include "SaveFile.h"
#include <fstream>
#include <sstream>
#include <stdexcept>


SaveFile::SaveFile(const std::string& filename):filename(filename){}

int SaveFile::readNumber(std::istream& stream) const{
    int number;
    if (!(stream >> number) || number < 0){
        throw std::runtime_error("Некорректное число в сохранении");
    }
    return number;
}

Coordinates SaveFile::readCoordinates(std::istream& stream) const{
    int x = readNumber(stream);
    int y = readNumber(stream);
    return Coordinates(x, y);
}

void SaveFile::readWord (std::istream& stream, const std::string& expected) const{ 
    std::string word;
    if (!(stream >> word) || word != expected){
        throw std::runtime_error("В сохранении ожидалось " + expected);
    }  
}

void SaveFile::writeRobot(std::ostream& stream, const SaveRobot& robot) const{
    stream << "robot " << robot.isPlayer << ' ' 
        << static_cast<int>(robot.side) << ' '
        << robot.pos.getX() << ' '
        << robot.pos.getY() << ' '
        << robot.health << ' '
        << robot.maxHealth << ' '
        << robot.attack << ' '
        << robot.energy << ' '
        << robot.maxEnergy << ' '
        << robot.exp << ' '
        << robot.expToUpRank << ' '
        << robot.rank << ' '
        << robot.visionRadius << ' '
        << robot.upgradePoints << '\n';
    stream <<"abilities " << robot.abilities.size() << '\n';
    for (const SaveAbility& ability : robot.abilities){
        stream << static_cast<int>(ability.type) << ' ' << ability.level << '\n';
    }
    stream << "statuses " << robot.statuses.size() <<'\n';
    for (const SaveStatus& status : robot.statuses){
        stream << static_cast<int>(status.type) << ' ' << status.value << '\n';
    }
}

SaveRobot SaveFile::readRobot(std::istream& stream) const{
    int isPlayer = readNumber(stream);
    int side = readNumber(stream);
    if (isPlayer > 1 || side > static_cast<int>(Side::enemy)){
        throw std::runtime_error("Некорректный тип робота");
    }
    Coordinates pos = readCoordinates(stream);
    SaveRobot robot{
        isPlayer == 1,
        static_cast<Side>(side),
        pos, 
        readNumber(stream),
        readNumber(stream),
        readNumber(stream),
        readNumber(stream),
        readNumber(stream),
        readNumber(stream),
        readNumber(stream),
        readNumber(stream),
        readNumber(stream),
        readNumber(stream),
        {}, {}
    };
    readWord(stream, "abilities");
    int abilityCnt = readNumber(stream);
    if (abilityCnt > static_cast<int>(AbilityType::teleport) + 1){        throw std::runtime_error("Слишком много способностей");
    }
    for (int i = 0; i < abilityCnt; i++){
        int type = readNumber(stream);
        int level = readNumber(stream);
        if (type > static_cast<int>(AbilityType::teleport)){
            throw std::runtime_error("Некорректный тип способности");
        }
        robot.abilities.push_back(SaveAbility{static_cast<AbilityType>(type), level});
    }

    readWord(stream, "statuses");
    int statusCnt = readNumber(stream);
    if (statusCnt > static_cast<int>(StatusType::shield) + 1){        throw std::runtime_error("Слишком много статусов");
    }
    for (int i = 0; i < statusCnt; i++){
        int type = readNumber(stream);
        int value = readNumber(stream);

        if (type > static_cast<int>(StatusType::shield)){
            throw std::runtime_error("Некорректный тип статуса");
        }
        robot.statuses.push_back(SaveStatus{static_cast<StatusType>(type), value});
    }

    return robot;
}


void SaveFile::write(const SaveData& data) const{
    std::ostringstream stream;
    stream << "mode " << static_cast<int>(data.mode) << '\n';
    stream << "level " << data.levelNumber << '\n';
    stream << "size " << data.width << ' ' << data.height << '\n';
    stream << "difficulty " << static_cast<int>(data.difficulty.getDifficulty())
        << ' ' << data.difficulty.getModifiers().size();

    for (Modifier modifier : data.difficulty.getModifiers()){
        stream << ' ' << static_cast<int>(modifier);
    }
    stream << '\n';
    stream << "abilityused " << data.abilityUsed << '\n';
    for (const Coordinates& pos : data.walls){
        stream << "wall " << pos.getX() << ' ' << pos.getY() << '\n';
    }
    for (const SaveFactory& factory : data.factories){
        stream << "factory " << factory.pos.getX() << ' ' << factory.pos.getY() << ' ' 
        << factory.spawnInterval << ' ' << factory.enemyRank << ' '
        << factory.turnsLeft << '\n';
    }
    for (const SaveCellStatus& status : data.cellStatuses){
        stream << "cellstatus " << status.pos.getX() << ' ' << status.pos.getY() << ' '
        << static_cast<int>(status.type) << '\n';
    }
    for (const SaveRobot& robot : data.robots){
        writeRobot(stream, robot);
    }
    for (const Coordinates& pos : data.openCells){
        stream << "opencells " << pos.getX() << ' ' << pos.getY() << '\n';
    }
    stream << "end\n";
    if(!stream){
        throw std::runtime_error("Ошибка формирования сохранения");
    }
    std::ofstream file(filename);
    if (!file.is_open()){
        throw std::runtime_error("Не удалось открыть файл сохранения");
    }
    file << stream.str();
    file.close();
    if (!file){
        throw std::runtime_error("Ошибка записи сохранения");
    }
}


SaveData SaveFile::read() const{
    std::ifstream file(filename);
    if (!file.is_open()){
        throw std::runtime_error("Файл сохранения не найден");
    }
    readWord(file, "mode");
    int mode = readNumber(file);
    if (mode > static_cast<int>(GameMode::endlessMode)){
        throw std::runtime_error("Некорректный режим игры");
    }
    readWord(file, "level");
    int levelNumber = readNumber(file);
    if (levelNumber == 0){
        throw std::runtime_error("Некорректный номер уровня");
    }
    readWord(file, "size");
    int width = readNumber(file);
    int height = readNumber(file);

    readWord(file, "difficulty");
    int difficulty = readNumber(file);
    if (difficulty > static_cast<int>(Difficulty::hard)){
        throw std::runtime_error("Некорректная сложность");
    }
    int modifiersCnt = readNumber(file);
    if (modifiersCnt > static_cast<int>(Modifier::noUpgrades) + 1){
        throw std::runtime_error("Слишком много модификаторов");
    }

    std::vector<Modifier> modifiers;
    for (int i = 0; i < modifiersCnt; i++){
        int modifier = readNumber(file);
        if (modifier > static_cast<int>(Modifier::noUpgrades)){
            throw std::runtime_error("Некорректный модификатор");
        }
        modifiers.push_back(static_cast<Modifier>(modifier));
    }
    readWord(file, "abilityused");
    int abilityUsed = readNumber(file);
    if (abilityUsed > 1){
        throw std::runtime_error("Некорректное значение abilityused");
    }
    SaveData data{static_cast<GameMode>(mode), levelNumber, width, height, 
        {}, {} , {}, {}, {}, {}};

    data.difficulty = DifficultySettings(static_cast<Difficulty>(difficulty), modifiers);
    data.abilityUsed = (abilityUsed == 1);

    std::string word;
    bool finish = false;
    while (!finish && file >> word){
        if (word == "wall"){
            data.walls.push_back(readCoordinates(file));
        }
        else if (word == "factory"){
            Coordinates pos = readCoordinates(file);
            int interval = readNumber(file);
            int rank = readNumber(file);
            int turns = readNumber(file);
            data.factories.push_back(SaveFactory{pos, interval, rank, turns});
        }
        else if(word == "cellstatus"){
            Coordinates pos = readCoordinates(file);
            int type = readNumber(file);
            if (type > static_cast<int>(StatusType::shield)){
                throw std::runtime_error("Некорректный тип статуса клетки");
            }
            data.cellStatuses.push_back(SaveCellStatus{pos, static_cast<StatusType>(type)});
        }
        else if (word == "robot"){
            data.robots.push_back(readRobot(file));
        }
        else if(word == "opencells"){
            data.openCells.push_back(readCoordinates(file));
        }
        else if (word == "end"){
            finish = true;
        }else{
            throw std::runtime_error("Неизвестная комнада " + word);
        }
    }
    std::string other;
    if (!finish || (file >> other) || file.bad()){
        throw std::runtime_error("Некорректный конец сохранения");
    }
    return data;
}