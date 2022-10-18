#ifndef COURSEWORK_H
#define COURSEWORK_H

#include "Assessment.h"

class Coursework : protected Assessment
{
public:
	void enterMark();
	void enterWeighting();
	void enterTitle();
};

#endif // !COURSEWORK_H