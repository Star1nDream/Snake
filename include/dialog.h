#pragma once
#include <string>

struct Data;

#define MAXWIDTH 168

struct DialogueData
{
    std::string text;

    bool active = false;

    float displayTimer = 0.0f;
    float displayDuration = 3.0f;

    float charTimer = 0.0f;
    int visibleChars = 0;

    float charInterval = 0.03f;
};

void DialogueShow(
    Data* data,
    const std::string& text,
    float duration = 3.0f
);

void DialogueUpdate(Data* data);

void DialogueDraw(Data* data);