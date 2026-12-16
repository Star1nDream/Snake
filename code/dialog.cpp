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
    std::stringstream stream(text);
    std::string segment;
    std::string output;

    while (std::getline(stream, segment, '\n'))
    {
        std::stringstream words(segment);

        std::string word;
        std::string line;

        while (words >> word)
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

            if (width > MAXWIDTH && !line.empty())
            {
                output += line + "\n";
                line = word;
            }
            else
            {
                line = testLine;
            }
        }

        output += line + "\n";
    }

    if (!output.empty())
        output.pop_back();

    return output;
}

void DialogueShow(
    Data* data,
    const std::string& text,
    float duration
)
{
    data->dialog.text = NewLiner(data->rsc.alagard, text, 18, 1.2);
    data->dialog.active = true;

    data->dialog.displayTimer = duration;
    //data->dialog.displayDuration = duration;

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
        1.2,
        WHITE
    );
}