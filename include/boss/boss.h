#pragma once

struct Data;


class Boss
{
public:
    virtual ~Boss() = default;

    virtual void Innit(Data* data) = 0;
    virtual void Update(Data* data) = 0;
    virtual bool Finished() =0;
    virtual bool Failed() = 0;

    virtual void Draw(Data* data)
    {
        DrawHealthBar(data);
        DrawDialogue(data);
        DrawBossSprite(data);

        DrawSpecialEffect(data);
    }

protected:
    virtual void DrawBossSprite(Data* data) = 0;
    virtual void DrawSpecialEffect(Data* data) {}

    void DrawHealthBar(Data* data);
    void DrawDialogue(Data* data);
};