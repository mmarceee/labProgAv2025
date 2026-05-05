#ifndef DTSPINNING_H
#define DTSPINNING_H

#include "dtClase.h"

class DtSpinning : public DtClase {
  private:
    int cantBicis;
  public:
    DtSpinning(int, string, Turno, int);
    ~DtSpinning();
    int getCantBicis();
    friend ostream& operator<<(ostream&, DtSpinning*);
};
#endif //DTSPINNING_H
