#include "Visualizer.h"
#include "Field.h"
#include "Robot.h"
#include "CellType.h"
#include "FogOfWar.h"
#include <iostream>

template <class Style>
DisplayThing Visualizer<Style>::symbForVisibleCell(const Field& field, const Robot* player, Coordinates pos) const{
    Robot* robot = field.whoInCell(pos);
    if (robot != nullptr){
        if (robot == player){
            return DisplayThing::player;
        }
        if (robot->getSide() == Side::friendly){
            return DisplayThing::ally;
        }
        return DisplayThing::enemy;
    }
    if (field.getCellType(pos) == CellType::factory){
        return DisplayThing::factory;
    }
    if (!field.posIsPassable(pos)){
        return DisplayThing::wall;
    }
    return DisplayThing::floor;
}

template <class Style>
DisplayThing Visualizer<Style>::symbForRememberedCell(const Field& field, Coordinates pos) const{
    if (field.getCellType(pos) == CellType::factory){
        return DisplayThing::factory;
    }
    return DisplayThing::wall;
}

template <class Style>
DisplayThing Visualizer<Style>::symbForCell(const Field& field, const FogOfWar& fog, const Robot* player, Coordinates pos) const{
    if (fog.isVisible(pos)){
        return symbForVisibleCell(field, player, pos);
    }
    if (fog.isDiscovered(pos)){
        return symbForRememberedCell(field, pos);
    }
    return DisplayThing::hidden;
}

template <class Style>
void Visualizer<Style>::printColumnNumbers(int width) const{
    std::cout << "    ";
    for (int x = 0; x < width; x++){
        if (x < 10){
            std::cout << ' ';
        }
        std::cout << x << "  ";
    }
    std::cout << '\n';
}

template <class Style>
void Visualizer<Style>::printRow(const Field& field, const FogOfWar& fog, const Robot* player, int y) const{
    if (y < 10){
        std::cout << ' ';
    }
    std::cout << y << " |";
    for (int x = 0; x < field.getWidth(); x++){
        Coordinates pos(x, y);
        DisplayThing thing = symbForCell(field, fog, player, pos);
        char symbol = style.symbol(mode, thing);
        DisplayColor color = cellColor(field, fog, pos, thing);
        std::cout << '_' << colorCode(color) << symbol << COLOR_RESET << "_|";
    }
    std::cout << '\n';
}

template <class Style>
void Visualizer<Style>::draw(const Field& field, const FogOfWar& fog, const Robot* player) const{
    printColumnNumbers(field.getWidth());
    for (int y = 0; y < field.getHeight(); y++){
        printRow(field, fog, player, y);
    }
    std::cout << '\n';
}

template <class Style>
void Visualizer<Style>::printActionResult(ActionResult result) const{
    switch (result){
        case ActionResult::moved:
            break;
        case ActionResult::interactionCompleted:
            std::cout << "Взаимодействие выполнено\n";
            break;
        case ActionResult::interactionFailed:
            std::cout << "Взаимодействие не удалось: не хватает энергии\n";
            break;
        case ActionResult::wayClosed:
            std::cout << "Путь закрыт\n";
            break;
        case ActionResult::movementBlocked:
            std::cout << "Вы замедлены и не можете двигаться (пропустите ход: p)\n";
            break;
    }
}

template <class Style>
DisplayColor Visualizer<Style>::cellColor(const Field& field, const FogOfWar& fog, Coordinates pos, DisplayThing thing) const{
    if (mode == DisplaySwitch::highlightStatusCells && fog.isVisible(pos) && !field.getCellStatuses(pos).empty()){
        return style.color(mode, DisplayThing::statusCell);
    }
    return style.color(mode, thing);
}

template <class Style>
const char* Visualizer<Style>::colorCode(DisplayColor color) const{
    switch (color){
        case DisplayColor::normal:
            return COLOR_RESET;
        case DisplayColor::red:
            return COLOR_RED;
        case DisplayColor::green:
            return COLOR_GREEN;
        case DisplayColor::yellow:
            return COLOR_YELLOW;
        case DisplayColor::blue:
            return COLOR_BLUE;
        case DisplayColor::white:
            return COLOR_WHITE;
        case DisplayColor::redOnYellow:
            return COLOR_RED_ON_YELLOW;
    }
    return COLOR_RESET;
}

template <class Style>
std::string Visualizer<Style>::abilityName(AbilityType type) const{
    switch (type){
        case AbilityType::aroundStrike:
            return "Удар вокруг";
        case AbilityType::farStrike:
            return "Дальний удар";
        case AbilityType::heal:
            return "Лечение";
        case AbilityType::teleport:
            return "Телепортация";
    }
    return "Неизвестная способность";
}

template <class Style>
std::string Visualizer<Style>::modeName() const{
    switch (mode){
        case DisplaySwitch::standard:
            return "стандартный";
        case DisplaySwitch::highlightEnemies:
            return "подсветка врагов";
        case DisplaySwitch::highlightImpassable:
            return "подсветка непроходимых клеток";
        case DisplaySwitch::highlightStatusCells:
            return "подсветка клеток со статусами";
    }
    return "неизвестный";
}

template <class Style>
void Visualizer<Style>::nextMode(){
    switch (mode){
        case DisplaySwitch::standard:
            mode = DisplaySwitch::highlightEnemies;
            break;
        case DisplaySwitch::highlightEnemies:
            mode = DisplaySwitch::highlightImpassable;
            break;
        case DisplaySwitch::highlightImpassable:
            mode = DisplaySwitch::highlightStatusCells;
            break;
        case DisplaySwitch::highlightStatusCells:
            mode = DisplaySwitch::standard;
            break;
    }
}

template <class Style>
void Visualizer<Style>::printMessage(const std::string& message) const{
    std::cout << message << '\n';
}

template <class Style>
void Visualizer<Style>::printAbilityTypes(const std::vector<AbilityType>& types) const{
    for (int index = 0; index < static_cast<int>(types.size()); index++){
        std::cout << index + 1 << ". " << abilityName(types[index]) << '\n';
    }
}

template <class Style>
void Visualizer<Style>::printPlayerInfo(const Robot& player) const{
    std::cout << "Здоровье: " << player.getHealth() << '/' << player.getMaxHealth() << '\n';
    std::cout << "Энергия: " << player.getEnergy() << '/' << player.getMaxEnergy() << '\n';
    std::cout << "Опыт: " << player.getExp() << '/' << player.getExpToUpRank() << '\n';
    std::cout << "Ранг: " << player.getRank() << '\n';
    std::cout << "Атака: " << player.getAttack() << '\n';
    std::cout << "Статусы: замедление " << player.getStatusValue(StatusType::slowdown) << ", перегрузка " << player.getStatusValue(StatusType::overload) << ", горение " << player.getStatusValue(StatusType::burning) << ", щит " << player.getStatusValue(StatusType::shield) << '\n';
    std::cout << "Режим отображения: " << modeName() << '\n';
}

template <class Style>
void Visualizer<Style>::printAbilities(const Robot& player) const{
    for (int index = 0; index < player.getCountAbility(); index++){
        std::cout << index + 1 << ". " << abilityName(player.getAbility(index).getType())
                  << " (уровень " << player.getAbility(index).getLevel() << ", сколько стоит энергии "<< player.getAbility(index).getSpendEnergy()<< ")\n";
    }
}

template <class Style>
void Visualizer<Style>::printImprovementMenu(const Robot& player, const std::vector<AbilityType>& newTypes, const std::vector<int>& upgradeIndex) const{
    int numb = 1;
    for (AbilityType type : newTypes){
        std::cout << numb << ". Получить: " << abilityName(type) << '\n';
        numb++;
    }
    for (int index : upgradeIndex){
        std::cout << numb << ". Улучшить: " << abilityName(player.getAbility(index).getType()) << '\n';
        numb++;
    }
}

template <class Style>
std::string Visualizer<Style>::commandName(Command command) const{
    switch (command){
        case Command::up:
            return "вверх";
        case Command::down:
            return "вниз";
        case Command::left:
            return "влево";
        case Command::right:
            return "вправо";
        case Command::skipTurn:
            return "пропуск хода";
        case Command::useAbility:
            return "способность";
        case Command::switchDisplay:
            return "режим отображения";
        case Command::saveGame:
            return "сохранить";
        case Command::loadGame:
            return "загрузить";
        case Command::exitToMune:
            return "выйти в меню";
    }
    return "";
}

template <class Style>
void Visualizer<Style>::printSettings(const std::map<char, Command>& settings) const{
    std::cout << "Управление: \n";
    for (const auto& i : settings){
        std::cout << i.first << " - " << commandName(i.second) << "; ";
    }
    std::cout << "\n";
}

template <class Style>
void Visualizer<Style>::printMainMenu() const{
    std::cout << "\nГЛАВНОЕ МЕНЮ\n";
    std::cout << "1. Создать новую игру\n";
    std::cout << "2. Загрузить существующую игру\n";
    std::cout << "3. Выход\n";
}

template <class Style>
void Visualizer<Style>::printModeMenu() const{
    std::cout << "\nВыбор режима\n";
    std::cout << "1. Фиксированные уровни\n";
    std::cout << "2. Случайные уровни\n";
    std::cout << "3. Бесконечный режим\n";
    std::cout << "0. Назад\n";
}


template <class Style>
std::string Visualizer<Style>::difficultyName(Difficulty difficulty) const{
    switch (difficulty){
        case Difficulty::easy:
            return "Лёгкая";
        case Difficulty::normal:
            return "Средняя";
        case Difficulty::hard:
            return "Сложная";
    }
    return "Неизвестная";
}

template <class Style>
std::string Visualizer<Style>::modifierName(Modifier modifier) const{
    switch (modifier){
        case Modifier::oneAbilityInTurn:
            return "Одна способность за ход";
        case Modifier::randomStatusEachTurn:
            return "Случайный статус каждый ход";
        case Modifier::keepStatuses:
            return "Статусы сохраняются между уровнями";
        case Modifier::noUpgrades:
            return "Нельзя улучшать способности";
    }
    return "Неизвестный модификатор";
}

template <class Style>
void Visualizer<Style>::printDifficultyMenu() const{
    std::cout << "\nВыбор сложности\n";
    std::cout << "1. Лёгкая\n";
    std::cout << "2. Средняя\n";
    std::cout << "3. Сложная\n";
}

template <class Style>
void Visualizer<Style>::printDifficulty(const DifficultySettings& settings) const{
    std::cout << "Сложность: " << difficultyName(settings.getDifficulty()) << '\n';
    for (Modifier modifier : settings.getModifiers()){
        std::cout << "Модификатор: " << modifierName(modifier) << '\n';
    }
}

template <class Style>
std::string Visualizer<Style>::getLoadError() const{
    return style.getLoadError();
}

template class Visualizer<StandartStyle>;
template class Visualizer<FileStyle>;