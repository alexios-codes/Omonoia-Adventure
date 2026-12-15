#include "quizscene.h"
#include "config.h"
#include "graphics.h"
#include "uistyle.h"
#include <algorithm>
#include <numeric>
#include <random>
#include <string>

// Layout, in canvas units: the professor is drawn in the picture on the left, the panel with
// the question and the answers is on the right
static const float PANEL_X = 645.0f;
static const float PANEL_Y = 285.0f;
static const float PANEL_WIDTH = 650.0f;
static const float PANEL_HEIGHT = 520.0f;
static const float PANEL_PADDING = 28.0f;

static const float TITLE_Y = 66.0f;
static const float TITLE_SIZE = 20.0f;

static const float QUESTION_TOP = 108.0f;
static const float QUESTION_SIZE = 24.0f;
static const float QUESTION_LINE_HEIGHT = 32.0f;

static const float ANSWER_FIRST_Y = 270.0f;
static const float ANSWER_STEP = 56.0f;
static const float ANSWER_WIDTH = 600.0f;
static const float ANSWER_HEIGHT = 46.0f;

static const float RESULT_Y = 505.0f;
static const float RESULT_SIZE = 26.0f;
static const float NEXT_WIDTH = 200.0f;
static const float NEXT_HEIGHT = 44.0f;

QuizScene::QuizScene(std::vector<Question> questions, int pass_score, SceneId on_pass, SceneId on_fail)
	: questions(std::move(questions)), pass_score(pass_score), on_pass(on_pass), on_fail(on_fail),
	next_button("NEXT", NEXT_WIDTH, NEXT_HEIGHT)
{
	background = std::make_unique<StaticImage>("quiz_bg.png",
		CANVAS_WIDTH / 2.0f, CANVAS_HIGHT / 2.0f, CANVAS_WIDTH, CANVAS_HIGHT);

	// One button for every possible answer of the longest question
	size_t most_answers = 0;
	for (const Question& q : this->questions)
		most_answers = std::max(most_answers, q.answers.size());

	for (size_t i = 0; i < most_answers; i++)
		answer_buttons.emplace_back("", ANSWER_WIDTH, ANSWER_HEIGHT);
}

void QuizScene::init()
{
	background->init();

	for (size_t i = 0; i < answer_buttons.size(); i++)
	{
		answer_buttons[i].init();
		answer_buttons[i].setPosition(PANEL_X, ANSWER_FIRST_Y + i * ANSWER_STEP);
	}

	next_button.init();
	next_button.setPosition(PANEL_X + PANEL_WIDTH / 2.0f - PANEL_PADDING - NEXT_WIDTH / 2.0f, RESULT_Y);
}

void QuizScene::enter()
{
	// Every visit starts from the first question
	current = 0;
	score = 0;
	startQuestion();
}

void QuizScene::startQuestion()
{
	phase = Phase::Answering;
	chosen = -1;

	// The answers appear in a different order every time
	static std::mt19937 engine{ std::random_device{}() };
	order.resize(question().answers.size());
	std::iota(order.begin(), order.end(), 0);
	std::shuffle(order.begin(), order.end(), engine);

	for (size_t i = 0; i < answer_buttons.size(); i++)
	{
		answer_buttons[i].clearTint();
		if (i < order.size())
			answer_buttons[i].setLabel(question().answers[order[i]]);
	}

	next_button.setLabel(current + 1 < questions.size() ? "NEXT" : "FINISH");
}

void QuizScene::updateAnswering(float dt)
{
	for (size_t i = 0; i < order.size(); i++)
	{
		answer_buttons[i].update(dt);
		if (!answer_buttons[i].isClicked())
			continue;

		chosen = static_cast<int>(i);
		if (isRight(chosen))
			score++;

		// Show the result: the right answer is green, a wrong choice is red
		for (size_t j = 0; j < order.size(); j++)
		{
			if (isRight(static_cast<int>(j)))
				answer_buttons[j].setTint(0.2f, 0.85f, 0.35f);
			else if (static_cast<int>(j) == chosen)
				answer_buttons[j].setTint(0.9f, 0.2f, 0.2f);
		}
		phase = Phase::Reviewing;
		return;
	}
}

void QuizScene::updateReviewing(float dt)
{
	next_button.update(dt);
	if (!next_button.isClicked())
		return;

	if (current + 1 < questions.size())
	{
		current++;
		startQuestion();
	}
	else
	{
		requestScene(score >= pass_score ? on_pass : on_fail);
	}
}

void QuizScene::update(float dt)
{
	if (phase == Phase::Answering)
		updateAnswering(dt);
	else
		updateReviewing(dt);
}

void QuizScene::draw()
{
	background->draw();
	ui::drawPanel(PANEL_X, PANEL_Y, PANEL_WIDTH, PANEL_HEIGHT);

	const float left = PANEL_X - PANEL_WIDTH / 2.0f + PANEL_PADDING;

	ui::drawText(left, TITLE_Y,  TITLE_SIZE,
		"QUESTION " + std::to_string(current + 1) + " / " + std::to_string(questions.size()),
		0.7f, 0.75f, 0.85f);

	const std::vector<std::string> lines = ui::wrapText(question().text, QUESTION_SIZE, PANEL_WIDTH - 2.0f * PANEL_PADDING);
	for (size_t i = 0; i < lines.size(); i++)
		ui::drawText(left, QUESTION_TOP + (i + 1) * QUESTION_LINE_HEIGHT, QUESTION_SIZE, lines[i]);

	for (size_t i = 0; i < order.size(); i++)
		answer_buttons[i].draw();

	if (phase == Phase::Reviewing)
	{
		if (isRight(chosen))
			ui::drawText(left, RESULT_Y + RESULT_SIZE * ui::BASELINE_OFFSET, RESULT_SIZE, "Correct!", 0.3f, 0.9f, 0.4f);
		else
			ui::drawText(left, RESULT_Y + RESULT_SIZE * ui::BASELINE_OFFSET, RESULT_SIZE, "Wrong!", 0.95f, 0.3f, 0.3f);

		next_button.draw();
	}
}
