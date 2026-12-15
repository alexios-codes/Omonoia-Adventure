#pragma once
#include <string>
#include <vector>

// A multiple choice question of the quiz: the text, the possible answers and which one is right
struct Question
{
	std::string text;
	std::vector<std::string> answers;
	int correct_answer;   // index in answers
};

// The C++ theory questions professor GP asks
std::vector<Question> cppTheoryQuestions();
