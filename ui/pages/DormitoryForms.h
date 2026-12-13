#ifndef DORMITORYFORMS_H
#define DORMITORYFORMS_H

#include <QString>

class DataService;
class QWidget;

// The small dialogs for dormitories and blocks.
namespace forms
{
void addDormitory(QWidget *window, DataService &data);
void editDormitory(QWidget *window, DataService &data, int id);
void addBlock(QWidget *window, DataService &data, int dormitoryId);
void renameBlock(QWidget *window, DataService &data, int dormitoryId, const QString &block);
void deleteBlock(QWidget *window, DataService &data, int dormitoryId, const QString &block);
}

#endif // DORMITORYFORMS_H
