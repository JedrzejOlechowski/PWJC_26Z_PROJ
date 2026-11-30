#ifndef NUMBERPARSING_H
#define NUMBERPARSING_H

#include <string>

// Liczba musi zajmować cały napis: "2x", "2.5" czy "" nie są poprawną liczbą całkowitą.
bool parseInt(const std::string& text, int& value);

// Zapis dziesiętny lub wykładniczy z kropką; "nan" i "inf" są parsowane, ale odrzuca je wywołujący.
bool parseDouble(const std::string& text, double& value);

#endif
