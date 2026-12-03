#include "Items.h"
#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include "Rooms.h"
#include "GameState.h"
#include "Animation.h"

#ifdef _WIN32
#include <windows.h>
#endif
#ifdef __APPLE__
#include <termios.h>
#include <unistd.h>
#endif
#ifdef __linux__
#include <cstring>
#include <termios.h>
#include <unistd.h>
#endif

using namespace std;
using namespace std::chrono;


Animation aniItem;
/*
NOTE 1 (Lifeboat): initially shown as a cutscene 1 line at a time, after its unlocked it simply prints the entire note

117 days since departure--
We didn't bring as many passengers as we had hoped. I already miss the sky.
But, the view is almost as intriguing from above.
I guess, in my mind, I had believed it would be more peaceful.
{Just the other day, I dreamt I was back home, outside looking up,
when a soft light crept out from my house as the front door inched open.
When I looked back at the sky, a crooked hand was reaching through a gap in the clouds.
It wanted to lead me somewhere. I didn't go.}

Grief is a guiding hand

*/
/*
NOTE 2:

218 days since departure--
Some of the other crew members have been talking about returning. I dont think it's
wise. After all, what's left for us to go back to? Isn't that the reason
we left? Some were bored, some where unhappy. Some wanted a temporary retreat,
others had never intended for it to be temporary at all. The fact remains,
we cannot operate this ship without a full crew. I've made my decision.

*/
/*
NOTE 2.5:

225 days since departure--

I witnessed the strangest thing today. I was reminiscing of Home with a passenger,
and they started telling me about their family. Apparently, some tragedy took
them from this person. They told me about a tunnel they used to drive through.
The children were frightened at first, but with each trip their curiosity and
amazement grew. It became a very pleasant destination over time, and the family
looked forward to each trip. While The Passenger was telling me this story,
they suddenly said something along the lines of "Really, I don't think I'd rather
be anyhwere else in this moment." An anguished expression spread across their face,
I watched it turn to regret, then panic. 
"I have to go." They said. Then suddenly,
they vanished. I must have zoned out before they left the room, because
I could swear it was as if their very being de-materialized before my
own eyes the moment they decided to go Home.


*/

/*
NOTE 3:

612 days since... leaving.
It's become very quiet around here.
It seems everybody wanted to go Home.
One by one, more and more of my companions simply... dissapeared.
Sometimes, I stand at the mouth of the hallway and shout,
just to hear another voice.
I keep having the same dream. There I lie,
and when I look away, the hand appears once again.
What would I find if I followed it?
I want to follow it, but I can't seem to move.
So, I just lie there.
And I lie
There I lie, and lie.

*/
/*
NOTE 4:

613 days of searching--
Last night, I was standing in the hallway,
preparing to shout.
I let out a guttural scream- As loudly as I could.
Until my lungs gave way, and my throat was sore.
But this time, the voice that answered back was not my own.
It asked me a question: 
"What are you searching for?"
"The truth,"
I answered.
"What do you fear?"
Again, I answered the voice:
"I fear what I might find."
"You live inside a lie. An ugly, horrid lie.
There is nothing you could find more terrifying than that."
I turned away and walked back to my quarters.
"I disagree." I whispered quietly.

*What if _________ I find is just a ____________?*

*/
/*
NOTE 5:

I have to escape it. The voice,
the hand, the questions they ask,
the promises they make.
I know what I'd find: a prettier lie.

I'd rather stay blind
than let the sky taint my mind.
I won't go back.
won't let them leave me behind.
They don't understand to begin.
When they do, I'll let them in.

Ask me a question. Fill my blanks in.
4 words you can find, 
in notes left behind,
2 words I search for,
and the 2 I will find.

*/

            /* END SEQUENCE IN ROOMS/FLIGHT DECK
            //Remove border for this sequence
            You see another person, their head resting on a table.
            You don't know them, but they seem familiar.
            They remind you of someone you once knew.
            You feel sad.
            They look up, weakly, and show a gentle smile.
            "I knew you'd understand."
            You feel a tear slowly crawl across your cheek.
            "Do you still want to go home?"
            [y]es [n]o
            //if the player selects no, the game restarts
            //flight deck will trigger this sequence again 
            //if passphrase is re-entered
            [y]es:
            They stand up slowly, and stumble towards you.
            They wrap their arms around your drone capsule. An embrace.
            They mutter into your ear:
            "You can go home now, (Player Name)"
            They crumple into the floor. They must be exhausted.

            WELCOME HOME.
            */
           /*
           
           string Rooms::flightDeck(GameState& state)
        {
           char ch = '0';
           ani.centeredTypingNoBorder({"You see another person, their head resting on a table."});
           ani.centeredTypingNoBorder({"You don't know them, but they seem familiar."});
           ani.centeredTypingNoBorder({"They remind you of someone you once knew.",
           "You feel sad."});
           ani.centeredTypingNoBorder({"They look up, weakly, and show a gentle smile.",
           "\"I knew you'd understand.\""});
           ani.centeredTypingNoBorder({"You feel a tear slowly crawl across your cheek."});
           while (ch != 'y' && ch != 'Y' && ch != 'n' && ch != 'N')
           {
                ch = ani.centeredTypingGetChar({"\"Do you still want to go home?\"", "[y]es       [n]o"});
                if (ch == 'n' || ch == 'N')
                {
                    return "restart";
                }
                else if (ch == 'y' || ch == 'Y')
                {
                    string name = state.getPlayerName();
                    ani.centeredTypingNoBorder({"They stand up slowly, and stumble towards you."});
                    ani.centeredTypingNoBorder({"They wrap their arms around your drone capsule. An embrace.", 
                        "They mutter into your ear:"});
                    ani.centeredTypingNoBorder({"\"You can go home now,\"", 
                        name});
                    ani.centeredTypingNoBorder({"They crumple into the floor. They must be exhausted."});
                    ani.centeredTypingNoBorderFinal({"WELCOME HOME."});
                    exit;
                    //return "end";
                }

           }
           
           //ani.centeredTypingNoBorder({""});
           return "end"; // wont compile on linux without a return
        }*/

void Items::fuelGauge(GameState& state)
{
    aniItem.printTextScreen({"Fuel owned: ", to_string(state.getFuelPlayer(state)), "Fuel in generator: ", to_string(state.getFuelGenerator(state))});
}

void Items::keycardFuelStorage(GameState& state)
{
    if (!state.isItemUnlocked(GameState::ItemName::KeycardFuelStorage, state))
    {
        state.unlockItem(GameState::ItemName::KeycardFuelStorage, state);
        aniItem.centeredTyping({"You find a small plastic card on the ground,",
        "You decide to send the nearest drone capsule to pick it up"});
    }
    aniItem.printTextScreen({
    "____________________________________________",
    "|                                          |",
    "|                                          |",
    "|                                          |",
    "|                                          |",
    "|                                          |",
    "|     This card grants access to the       |", 
    "|            Fuel Storage Room             |", 
    "|                                          |",
    "|                                          |",
    "|                                          |",
    "|                                          |",
    "--------------------------------------------"});
}


void Items::noteIntro(GameState& state)
{
    aniItem.centeredTypingNoBorder({"I remember a place we now call The Home Planet.",
    "Some of the younger passengers on this ship were born after", 
    "the last of us left it behind."});
    aniItem.centeredTypingNoBorder({"Since then, we've floated past colony after colony--",
    "each one at maximum capacity."});
    aniItem.centeredTypingNoBorder({"We remain resolute.", "-Author"});
}

void Items::noteInstructions(GameState& state)
{
    aniItem.centeredTyping({"Welcome To The Skypiercer", "Surveillance System!"});
    aniItem.centeredTyping({"The operator of this remote surveillance system may interact",
    "with items on the ship by following the prompts on their screen"},
    {"The operator of this remote surveillance system may interact",
    "with items on the ship by following the prompts on their screen"});
    aniItem.centeredTyping({"/The operator may access cameras in rooms",
    "according to security clearance./",
    "/If the operator requires physical interaction with objects,",
    "the system will automatically route control", 
    "to the nearest available remote drone capsule./"},
    {"/The operator may access cameras in rooms",
    "according to security clearance./",
    "/If the operator requires physical interaction with objects,",
    "the system will automatically route control", 
    "to the nearest available remote drone capsule./"});
}

void Items::note1( GameState& state)
{
    if (!state.isItemUnlocked(GameState::ItemName::Note1, state))
    {
        aniItem.centeredTyping({"117 days since departure--"});
        aniItem.centeredTyping({"We didn't bring as many passengers as we had hoped.", "I already miss the sky."});
        aniItem.centeredTyping({"But, the view is almost as intriguing from above."});
        aniItem.centeredTyping({"I guess, in my mind, I had believed it would be more peaceful."});
        aniItem.centeredTyping({"Just the other day, I dreamt I was back home, outside looking up,", 
            "when a soft light crept out from my house as the front door inched open.", 
            "When I looked back at the sky,", "a crooked hand was reaching through a gap in the clouds.", 
            "It wanted to lead me somewhere. I didn't go."});
        aniItem.centeredTyping({"Grief is a guiding hand"});
        state.unlockItem(GameState::ItemName::Note1, state);
    }
    else
    {
        aniItem.printTextScreen({"117 days since departure--",
            "We didn't bring as many passengers as we had hoped.",
            "I already miss the sky.",
            "But, the view is almost as intriguing from above.",
            "I guess, in my mind, I had believed it would be more peaceful.",
            "Just the other day, I dreamt I was back home, outside looking up,",
            "when a soft light crept out from my house as the front door inched open.",
            "When I looked back at the sky,",
            "a crooked hand was reaching through a gap in the clouds.",
            "It wanted to lead me somewhere. I didn't go."});
        aniItem.printTextScreen({"Grief is a guiding hand"});
    }
}

void Items::note2( GameState& state)
{
        if (!state.isItemUnlocked(GameState::ItemName::Note2, state))
        {
            aniItem.centeredTyping({"Some of the other crew members have been talking about returning.",
            "I dont think it's wise."});
            aniItem.centeredTyping({"After all, what's left for us to go back to?", 
            "Isn't that the reason we left?"});
            aniItem.centeredTyping({"Some were bored, some where unhappy.", 
            "Some wanted a temporary retreat,", 
            "others had never intended for it to be temporary at all."});
            aniItem.centeredTyping({"The fact remains, we cannot operate this ship without a full crew.", 
            "I've made my decision."});
            state.unlockItem(GameState::ItemName::Note2, state);
        }
        else
        {
            aniItem.printTextScreen({"Some of the other crew members have been talking about returning.", 
                "I dont think it's wise.", 
                "After all, what's left for us to go back to?", 
                "Isn't that the reason we left?", 
                "Some were bored, some where unhappy.", 
                "Some wanted a temporary retreat,", 
                "others had never intended for it to be temporary at all.", 
                "The fact remains, we cannot operate this ship without a full crew.", 
                "I've made my decision."});
        }
}
/* NOTE DISCOVERED LAST, in observation dome
225 days since departure--

I witnessed the strangest thing today. I was reminiscing of Home with a passenger,
and they started telling me about their family. Apparently, some tragedy took
them from this person. They told me about a tunnel they used to drive through.
The children were frightened at first, but with each trip their curiosity and
amazement grew. It became a very pleasant destination over time, and the family
looked forward to each trip. While The Passenger was telling me this story,
they suddenly said something along the lines of "Really, I don't think I'd rather
be anyhwere else in this moment." An anguished expression spread across their face,
I watched it turn to regret, then panic. 
"I have to go." They said. Then suddenly,
they vanished. I must have zoned out before they left the room, because
I could swear it was as if their very being de-materialized before my
own eyes the moment they decided to go Home.
*/

void Items::note25( GameState& state)
{
    if (!state.isItemUnlocked(GameState::ItemName::Note25, state))
    {
        aniItem.centeredTyping({"225 days since departure--"});
        aniItem.centeredTyping({"I witnessed the strangest thing today.",
        "I was reminiscing of Home with a passenger, and they started",
        "telling me about their family."});
        aniItem.centeredTyping({"Apparently, some tragedy took them from this person.",
        "They told me about a tunnel they used to drive through.",
        "The children were frightened at first, but with each trip their curiosity",
        "and amazement grew."});
        aniItem.centeredTyping({"It became a very pleasant destination over time,",
        "and the family looked forward to each trip."});
        aniItem.centeredTyping({"While The Passenger was telling me this story,",
        "they suddenly said something along the lines of",
        "\"Really, I don't think I'd rather be anyhwere else right now\""});
        aniItem.centeredTyping({"An anguished expression spread across their face,",
        "I watched it turn to regret, then panic."});
        aniItem.centeredTypingNoWait({"\"I have to go.\""}, 3);
        aniItem.centeredTypingNoWait({"\"I have to go.\""}, 1);
        aniItem.centeredTypingNoWait({"\"I have to go.\""}, 3);
        aniItem.centeredTyping({"\"I have to go.\" They said. Then suddenly,",
        "they vanished."},{"\"I have to go.\""});
        aniItem.centeredTyping({"I must have zoned out before they left the room,",
        "because I could swear it was as if their very being",
        "de-materialized before my own eyes the moment they decided to go Home."});
        state.unlockItem(GameState::ItemName::Note25, state);
    }
    else
    {
        aniItem.printTextScreen({"225 days since departure--",
        "I witnessed the strangest thing today.",
        "I was reminiscing of Home with a passenger, and they started",
        "telling me about their family.",
        "Apparently, some tragedy took them from this person.",
        "They told me about a tunnel they used to drive through.",
        "The children were frightened at first, but with each trip their curiosity",
        "and amazement grew.",
        "It became a very pleasant destination over time,",
        "and the family looked forward to each trip.",
        "While The Passenger was telling me this story,",
        "they suddenly said something along the lines of",
        "\"Really, I don't think I'd rather be anyhwere else right now\"",
        "An anguished expression spread across their face,",
        "I watched it turn to regret, then panic.",
        "\"I have to go.\" They said. Then suddenly,",
        "they vanished.",
        "I must have zoned out before they left the room,",
        "because I could swear it was as if their very being",
        "de-materialized before my own eyes the moment they decided to go Home.",
    });
    }
}


void Items::note3( GameState& state)
{
            if (!state.isItemUnlocked(GameState::ItemName::Note3, state))
        {
            aniItem.centeredTyping({"612 days since... leaving."});
            aniItem.centeredTyping({"It's become very quiet around here."});
            aniItem.centeredTyping ({"It seems everybody wanted to go Home.",
            "One by one, more and more of my companions simply... disappeared."});
            aniItem.centeredTyping({"Sometimes, I stand at the mouth of the hallway and shout,",
            "just to hear another voice."});
            aniItem.centeredTyping({"I keep having the same dream.",
            "There I lie, and when I look away,",
            "the hand appears once again."});
            aniItem.centeredTyping({"What would I find if I followed it?"});
            aniItem.centeredTyping({"I want to follow it, but I can't seem to move."});
            aniItem.centeredTyping({"So, I just lie there."});
            aniItem.centeredTyping({"So, I just lie there.", 
                "And I lie"},
            {"So, I just lie there."});
            aniItem.centeredTyping({"So, I just lie there.", 
                "And I lie", "There I lie, and lie"},
            {"So, I just lie there.", "And I lie"});
            state.unlockItem(GameState::ItemName::Note3, state);
        }
        else
        {
            aniItem.printTextScreen({"612 days since... leaving.",
            "It's become very quiet around here.",
            "It seems everybody wanted to go Home.",
            "One by one, more and more of my companions simply... disappeared."
            "Sometimes, I stand at the mouth of the hallway and shout,",
            "just to hear another voice.",
            "I keep having the same dream.",
            "There I lie, and when I look away,",
            "the hand appears once again.",
            "What would I find if I followed it?",
            "I want to follow it, but I can't seem to move.",
            "So, I just lie there.",
            "And I lie",
            "There I lie, and lie"});
        }
}

void Items::note4( GameState& state)
{
    if (!state.isItemUnlocked(GameState::ItemName::Note4, state))
    {
        aniItem.centeredTyping({"613 days of searching--"});
        aniItem.centeredTyping({"Last night, I was standing in the hallway,", 
        "preparing to shout."});
        aniItem.centeredTyping({"I let out a guttural scream- As loudly as I could.",
        "Until my lungs gave way, and my throat was sore."});
        aniItem.centeredTyping({"But this time, the voice that answered back was not my own.",
        "It asked me a question: "});
        aniItem.centeredTyping({"\"What are you searching for?\""});
        aniItem.centeredTyping({"\"The truth,\"",
        "I answered."});
        aniItem.centeredTyping({"\"What do you fear?\""});
        aniItem.centeredTyping({"Again, I answered the voice:",
        "\"I fear what I might find.\""});
        aniItem.centeredTyping({"\"You live inside a lie. An ugly, horrid lie.",
        "There is nothing you could find more terrifying than that.\""});
        aniItem.centeredTyping({"I turned away and walked back to my quarters."});
        aniItem.centeredTyping({"\"I disagree.\" I whispered quietly."});
        aniItem.centeredTyping({"*What if ___ _____ I find is just a ________ ___?*"});

        state.unlockItem(GameState::ItemName::Note4, state);
    }
    else
    {
        aniItem.printTextScreen({"613 days of searching--",
        "Last night, I was standing in the hallway,",
        "preparing to shout.",
        "I let out a guttural scream- As loudly as I could.",
        "Until my lungs gave way, and my throat was sore.",
        "But this time, the voice that answered back was not my own.",
        "It asked me a question: ",
        "\"What are you searching for?\"",
        "\"The truth,\"",
        "I answered.",
        "\"What do you fear?\"",
        "Again, I answered the voice:",
        "\"I fear what I might find.\"",
        "\"You live inside a lie. An ugly, horrid lie.",
        "There is nothing you could find more terrifying than that.\"",
        "I turned away and walked back to my quarters.",
        "\"I disagree.\" I whispered quietly."});
        aniItem.centeredTyping({"*What if ___ _____ I find is just a ________ ___?*"});
    }
}

void Items::note5( GameState& state)
{
    if (!state.isItemUnlocked(GameState::ItemName::Note5, state))
    {
        aniItem.centeredTyping({"I have to escape it. The voice,",
        "the hand, the questions they ask,",
        "the promises they make.",
        "I know what I'd find: a prettier lie."});
        aniItem.centeredTyping({"I'd rather stay blind",
        "than let the sky taint my mind.",
        "I won't go back.",
        "won't let them leave me behind."});
        aniItem.centeredTyping({"They don't understand to begin.",
        "When they do, I'll let them in."});
        aniItem.centeredTyping({"Ask me the whole question. Fill my blanks in.",
        "4 words you can find",
        "in notes left behind,",
        "2 words I search for,",
        "and the 2 I will find."});
        state.unlockItem(GameState::ItemName::Note5, state);
    }
    else
    {
        aniItem.printTextScreen({"I have to escape it. The voice,",
        "the hand, the questions they ask,",
        "the promises they make.",
        "I know what I'd find: a prettier lie.",
        "I'd rather stay blind",
        "than let the sky taint my mind.",
        "I won't go back.",
        "won't let them leave me behind.",
        "They don't understand to begin.",
        "When they do, I'll let them in.",
        "Ask me the whole question. Fill my blanks in.",
        "4 words you can find",
        "in notes left behind,",
        "2 words I search for,",
        "and the 2 I will find."});
    }
}

