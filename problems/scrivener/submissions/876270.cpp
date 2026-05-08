#include<ext/rope>
__gnu_cxx::crope v[1<<20];int c;void Init(){}void TypeLetter(char L){v[c]=v[c++]+L;}void UndoCommands(int U){v[c]=v[c++-U];}char GetLetter(int P){return v[c][P];}