#include "questions.h"

std::vector<Question> cppTheoryQuestions()
{
	// The first answer of each question is the right one (the quiz shuffles the answers every time)
	return {
		{
			"Which keyword makes a member function be chosen at run time, through a pointer or a reference to the base class?",
			{ "virtual", "static", "inline", "friend" },
			0
		},
		{
			"A base class has a NON-virtual destructor. What happens when a derived object is deleted through a base class pointer?",
			{ "Undefined behavior (derived part may leak)", "Both destructors run in the right order",
			  "The program does not compile", "Only the derived destructor runs" },
			0
		},
		{
			"Which STL container keeps unique keys sorted and maps each key to a value?",
			{ "std::map<K, V>", "std::vector<T>", "std::queue<T>", "std::stack<T>" },
			0
		}
	};
}
