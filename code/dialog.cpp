#include "dialog.h"
#include "data.h"
#include <sstream>

std::string NewLiner(
    Font font,
    const std::string& text,
    float fontSize,
    float spacing
)
{
    std::istringstream stream(text);// makes input processable

    std::string output; // complete text with \n
    std::string line; //current single line of text
    std::string word; // get one single word from original text

    while (stream >> word)
    {
        std::string testLine = line.empty()
            ? word
            : line + " " + word;

        float width = MeasureTextEx(
            font,
            testLine.c_str(),
            fontSize,
            spacing
        ).x;

        if(width > MAXWIDTH && !line.empty()) //too wide
        {
            output += (line + '\n'); //current line measurement complete, inserts in with \n
            line = word; //new line starts with the too-long-to-fit word
        }
        else
        {
            line=testLine; //width is okay, renew the current line 
        }

    }

    output += line; //put in the last line

    return output;
}

void DialogueShow(
    Data* data,
    const std::string& text,
    float duration
)
{
    data->dialog.text = NewLiner(data->rsc.alagard, text, 18, 1);
    data->dialog.active = true;

    data->dialog.displayTimer = 3.0f;
    data->dialog.displayDuration = duration;

    data->dialog.visibleChars = 0;
    data->dialog.charTimer = 0.0f;
}

void DialogueUpdate(Data* data)
{
    auto& d = data->dialog; // shorten the path from data->dialog to d

    if (!d.active) return;

    
    d.charTimer += GetFrameTime();

    if (d.charTimer >= d.charInterval)
    {
        d.charTimer = 0.0f;
        d.visibleChars++;
    }
    if(d.visibleChars >= d.text.size())
    {
        d.displayTimer -= GetFrameTime();
    }

    if (d.displayTimer <= 0)
    {
        d.active = false;
    }
}

void DialogueDraw(Data* data)
{
    auto& d = data->dialog;

    if (!d.active) return;

    // 文字
    std::string shownText = d.text.substr(0, d.visibleChars);

    DrawTextEx(
        data->rsc.alagard,
        shownText.c_str(),
        {755, 225},
        18,
        1,
        WHITE
    );
}