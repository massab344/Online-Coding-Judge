#ifndef PROBLEMBANK_H
#define PROBLEMBANK_H

#include "../ds/MyString.h"
#include "../ds/IntArray.h"
#include "../ds/ProblemPtrArray.h"
#include "../ds/IntArrayPtrArray.h"
#include "../domain/Problem.h"
#include "PersistenceManager.h"

class ProblemBank {
private:
  PersistenceManager *persistence;
  ProblemPtrArray problemsById;
  IntArrayPtrArray byDifficulty;

  int nextRng();

public:
  ProblemBank(Volume *vol, PersistenceManager *pm);
  ~ProblemBank();

  void seedToVfs();
  int loadFromVfs();
  Problem *getById(int id) const;
  void getByDifficulty(int difficulty, ProblemPtrArray &out) const;
  void getAll(ProblemPtrArray &out) const;
  void getRandomSet(int count, int minDiff, int maxDiff, IntArray &out);
  int getCount() const;
};

#endif
