#ifndef SEEDDATA_H
#define SEEDDATA_H

#include <QDate>

class University;

namespace seed
{
// Fills an empty university with consistent sample data for the first run.
void fill(University &university, const QDate &today);
}

#endif // SEEDDATA_H
