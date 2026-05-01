#ifndef ETUDIANT_H
#define ETUDIANT_H

#include <QString>
class Etudiant
{

public:
    QString m_nom;
    QString m_prenom;
    QString m_niveau;
    QString m_mention;
    Etudiant();
    ~Etudiant();
};

#endif // ETUDIANT_H
