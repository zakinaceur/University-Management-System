#include "pages/DormitoryForms.h"

#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>

#include "dialogs/Dialogs.h"
#include "services/DataService.h"
#include "widgets/Controls.h"
#include "widgets/Overlay.h"

namespace
{
QSpinBox *number(int value, int maximum)
{
    auto *box = new QSpinBox;
    box->setRange(1, maximum);
    box->setValue(value);
    return box;
}
}

namespace forms
{
void addDormitory(QWidget *window, DataService &data)
{
    FormDialog dialog(QObject::tr("Add dormitory"), QObject::tr("Add dormitory"), window);
    auto *name = new QLineEdit;
    auto *address = new QLineEdit;
    dialog.addField(QObject::tr("Name"), name);
    dialog.addField(QObject::tr("Address"), address);
    dialog.setSubmit([&] { return data.addDormitory(name->text(), address->text()); });
    Overlay::exec(window, dialog);
}

void editDormitory(QWidget *window, DataService &data, int id)
{
    const Dormitory *dormitory = data.dormitory(id);
    if (!dormitory) {
        return;
    }
    FormDialog dialog(QObject::tr("Edit dormitory"), QObject::tr("Save"), window);
    auto *name = new QLineEdit(QString::fromStdString(dormitory->getName()));
    auto *address = new QLineEdit(QString::fromStdString(dormitory->getAddress()));
    dialog.addField(QObject::tr("Name"), name);
    dialog.addField(QObject::tr("Address"), address);
    dialog.setSubmit([&] { return data.editDormitory(id, name->text(), address->text()); });

    bool remove = false;
    QPushButton *drop = ui::button(QObject::tr("Delete"), "danger");
    QObject::connect(drop, &QPushButton::clicked, &dialog, [&] {
        remove = true;
        dialog.reject();
    });
    dialog.addExtraButton(drop);
    Overlay::exec(window, dialog);

    if (remove
        && ConfirmDialog::ask(window, QObject::tr("Delete dormitory?"),
                              QObject::tr("This removes its blocks, rooms and restaurant. This "
                                          "cannot be undone."), QObject::tr("Delete"))) {
        const QString problem = data.deleteDormitory(id);
        if (!problem.isEmpty()) {
            emit data.notify(problem, true);
        }
    }
}

void addBlock(QWidget *window, DataService &data, int dormitoryId)
{
    FormDialog dialog(QObject::tr("Add block"), QObject::tr("Add block"), window);
    auto *name = new QLineEdit;
    QSpinBox *floors = number(4, 20);
    QSpinBox *rooms = number(5, 50);
    QSpinBox *beds = number(4, 10);
    dialog.addField(QObject::tr("Block name"), name);
    dialog.addField(QObject::tr("Floors"), floors);
    dialog.addField(QObject::tr("Rooms per floor"), rooms);
    dialog.addField(QObject::tr("Beds per room"), beds);
    dialog.setSubmit([&] {
        return data.addBlock(dormitoryId, name->text(), floors->value(), rooms->value(),
                             beds->value());
    });
    Overlay::exec(window, dialog);
}

void renameBlock(QWidget *window, DataService &data, int dormitoryId, const QString &block)
{
    FormDialog dialog(QObject::tr("Edit block"), QObject::tr("Save"), window);
    auto *name = new QLineEdit(block);
    dialog.addField(QObject::tr("Block name"), name);
    dialog.setSubmit([&] { return data.renameBlock(dormitoryId, block, name->text()); });
    Overlay::exec(window, dialog);
}

void deleteBlock(QWidget *window, DataService &data, int dormitoryId, const QString &block)
{
    if (!ConfirmDialog::ask(window, QObject::tr("Delete block?"),
                            QObject::tr("Block %1 and its rooms will be removed.").arg(block),
                            QObject::tr("Delete"))) {
        return;
    }
    const QString problem = data.deleteBlock(dormitoryId, block);
    if (!problem.isEmpty()) {
        emit data.notify(problem, true);
    }
}
}
