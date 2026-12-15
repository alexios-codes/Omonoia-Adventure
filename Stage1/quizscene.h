#pragma once
#include "scene.h"
#include "staticimage.h"
#include "button.h"
#include "questions.h"
#include <memory>
#include <vector>

// The questions of professor GP: one multiple choice question at a time, the answers are buttons.
// After a click the result is shown (right answer green, wrong choice red) and the player
// continues with another click. At the end the scene on_pass starts if the player answered at
// least pass_score questions correctly, otherwise the scene on_fail starts.
class QuizScene : public Scene
{
	// Answering: waiting for the player to choose. Reviewing: the result of the choice is shown.
	enum class Phase { Answering, Reviewing };

	std::vector<Question> questions;
	int pass_score;
	SceneId on_pass;
	SceneId on_fail;

	std::unique_ptr<StaticImage> background;
	std::vector<Button> answer_buttons;   // as many as the question with the most answers
	Button next_button;

	Phase phase = Phase::Answering;
	size_t current = 0;                   // the question being asked
	int score = 0;                        // right answers so far
	std::vector<int> order;               // order[i] = which answer is shown on the i-th button
	int chosen = -1;                      // the button the player clicked (during Reviewing)

	const Question& question() const { return questions[current]; }
	bool isRight(int button) const { return order[button] == question().correct_answer; }

	void startQuestion();                 // shuffles the answers and prepares the buttons
	void updateAnswering(float dt);
	void updateReviewing(float dt);

public:
	QuizScene(std::vector<Question> questions, int pass_score, SceneId on_pass, SceneId on_fail);

	void init() override;
	void enter() override;
	void update(float dt) override;
	void draw() override;
};
