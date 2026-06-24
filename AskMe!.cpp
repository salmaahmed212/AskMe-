#include <bits/stdc++.h>
using namespace std;
class Question
{
private:
    int Question_Id;
    int Parent_Question_Id;
    int From_User_Id;
    int To_User_Id;
    bool Is_Anonymous;
    string Question_Text;
    string Answer_Text;

public:
    Question(int Q_Id, int P_Q_Id, int F_U_Id,
             int T_U_Id, bool Is_Anon, string Q_Text) : 
             Question_Id(Q_Id), Parent_Question_Id(P_Q_Id), From_User_Id(F_U_Id),
             To_User_Id(T_U_Id), Is_Anonymous(Is_Anon), Question_Text(Q_Text),
             Answer_Text("") {}
    void Set_Answer(string A_Text)
    {
        Answer_Text = A_Text;
    }

    int Get_Question_Id() const
    {
        return Question_Id;
    }

    int Get_Parent_Question_Id() const
    {
        return Parent_Question_Id;
    }

    int Get_From_User_Id() const
    {
        return From_User_Id;
    }

    int Get_To_User_Id() const
    {
        return To_User_Id;
    }

    bool Get_Is_Anonymous() const
    {
        return Is_Anonymous;
    }

    string Get_Question_Text() const
    {
        return Question_Text;
    }

    string Get_Answer_Text() const
    {
        return Answer_Text;
    }
};

class User
{
private:
    int User_Id;
    string User_Name;
    string User_Password;
    string User_Email;
    string Full_Name;
    bool Allow_Anonymous_Questions;

public:
    User(int U_Id, string U_Name, string U_Password,
         string U_Email, string F_Name, bool Allow_Anon) : 
         User_Id(U_Id), User_Name(U_Name), User_Password(U_Password),
         User_Email(U_Email), Full_Name(F_Name), Allow_Anonymous_Questions(Allow_Anon) {}

    int Get_User_Id() const
    {
        return User_Id;
    }

    string Get_User_Name() const
    {
        return User_Name;
    }

    string Get_User_Password() const
    {
        return User_Password;
    }

    string Get_User_Email() const
    {
        return User_Email;
    }

    string Get_Full_Name() const
    {
        return Full_Name;
    }

    bool Get_Allow_Anonymous_Questions() const
    {
        return Allow_Anonymous_Questions;
    }
};

class AskMeSystem
{
private:
    vector<User> Users;
    vector<Question> Questions;
    User *CurrentUser;
    int LastQuestionId = 0;
    int LastUserId = 0;
public:
    AskMeSystem() : CurrentUser(nullptr) , 
    LastQuestionId(0), LastUserId(0) {}

    User *GetCurrentUser()
    {
        return CurrentUser;
    }

    void LoadUser(string line)
    {
        string user_id, user_name, password,
            email, full_name, allow_anon;
        int i = 0;
        for (char c : line)
        {
            if (c == ',')
            {
                i++;
                continue;
            }
            switch (i)
            {
            case 0:
                user_id += c;
                break;
            case 1:
                user_name += c;
                break;
            case 2:
                password += c;
                break;
            case 3:
                email += c;
                break;
            case 4:
                full_name += c;
                break;
            case 5:
                allow_anon += c;
                break;
            }
        }
        int id = stoi(user_id);
        bool allow = (allow_anon == "true") ? true : false;
        LastUserId = max(LastUserId, id);
        User newUser(id, user_name, password, email, full_name, allow);
        Users.push_back(newUser);
    }

    void LoadQuestion(string line)
    {
        string question_id, parent_question_id, from_user_id,
            to_user_id, is_anonymous, question_text, answer_text;
        int i = 0;
        for (char c : line)
        {
            if (c == ',')
            {
                i++;
                continue;
            }
            switch (i)
            {
            case 0:
                question_id += c;
                break;
            case 1:
                parent_question_id += c;
                break;
            case 2:
                from_user_id += c;
                break;
            case 3:
                to_user_id += c;
                break;
            case 4:
                is_anonymous += c;
                break;
            case 5:
                question_text += c;
                break;
            case 6:
                answer_text += c;
                break;
            }
        }
        int q_id = stoi(question_id);
        int p_q_id = stoi(parent_question_id);
        int f_u_id = stoi(from_user_id);
        int t_u_id = stoi(to_user_id);
        bool is_anon = (is_anonymous == "true") ? true : false;
        LastQuestionId = max(LastQuestionId, q_id);
        Question newQuestion(q_id, p_q_id, f_u_id, t_u_id, is_anon, question_text);
        newQuestion.Set_Answer(answer_text);
        Questions.push_back(newQuestion);
    }

    void DoLogin()
    {
        string user_name, password;
        cout << "Enter your username: ";
        cin >> user_name;
        cout << "Enter your password: ";
        cin >> password;
        for (User &user : Users)
        {
            if (user.Get_User_Name() == user_name && user.Get_User_Password() == password)
            {
                CurrentUser = &user;
                cout << "Login successful!\n";
                return;
            }
        }
        cout << "Invalid username or password.\n";
    }

    void DoSignUp()
    {
        string user_name, password, email, full_name;
        bool allow_anon;
        cout << "Enter your username: ";
        cin >> user_name;
        for (User &user : Users)
        {
            if (user.Get_User_Name() == user_name)
            {
                cout << "Username already exists. Please choose another one.\n";
                return;
            }
        }
        cout << "Enter your password: ";
        cin >> password;
        cout << "Enter your email: ";
        cin >> email;
        cout << "Enter your full name: ";
        cin.ignore();
        getline(cin, full_name);
        cout << "Allow anonymous questions? (1 for true / 0 for false): ";
        cin >> allow_anon;
        LastUserId++; 
        int new_id = LastUserId;
        User newUser(new_id, user_name, password, email, full_name, allow_anon);
        Users.push_back(newUser);
        cout << "Sign up successful! You can now log in.\n";
    }

    void DoLogout()
    {
        CurrentUser = nullptr;
        cout << "Logged out successfully.\n";
    }

    void PrintQuestionsToMe()
    {
        if (CurrentUser == nullptr)
        {
            cout << "Please log in to view your questions.\n";
            return;
        }
        for (const Question &question : Questions)
        {
            if (question.Get_To_User_Id() == CurrentUser->Get_User_Id() && question.Get_Parent_Question_Id() == -1)
            {
                cout << "Question ID: (" << question.Get_Question_Id() << ")\n";
                cout << "From: " << question.Get_From_User_Id() << "\n";
                cout << "Question: " << question.Get_Question_Text() << "\n";
                if (!question.Get_Answer_Text().empty())
                {
                    cout << "Answer: " << question.Get_Answer_Text() << "\n";
                }
                else
                {
                    cout << "Answer: (Not answered yet)\n";
                }
                for (const Question &subQuestion : Questions)
                {
                    if (subQuestion.Get_Parent_Question_Id() == question.Get_Question_Id())
                    {
                        cout << "  Sub-question ID: (" << subQuestion.Get_Question_Id() << ")\n";
                        cout << "  From: " << subQuestion.Get_From_User_Id() << "\n";
                        cout << "  Question: " << subQuestion.Get_Question_Text() << "\n";
                        if (!subQuestion.Get_Answer_Text().empty())
                        {
                            cout << "  Answer: " << subQuestion.Get_Answer_Text() << "\n";
                        }
                        else
                        {
                            cout << "  Answer: (Not answered yet)\n";
                        }
                    }
                }
            }
        }
    }

    void PrintQuestionsFromMe()
    {
        if (CurrentUser == nullptr)
        {
            cout << "Please log in to view your questions.\n";
            return;
        }
        cout << "Questions asked by you:\n";
        for (const Question &question : Questions)
        {
            if (question.Get_From_User_Id() == CurrentUser->Get_User_Id())
                cout << "Question ID: (" << question.Get_Question_Id() << ")\n";
            if (question.Get_Parent_Question_Id() != -1)
            {
                cout << "Thread to Q: " << question.Get_Parent_Question_Id() << "\n";
            }
            cout << "To: " << question.Get_To_User_Id() << "\n";
            cout << "Question: " << question.Get_Question_Text() << "\n";
            if (!question.Get_Answer_Text().empty() && question.Get_Answer_Text() != "NOT_ANSWERED_YET")
            {
                cout << "Answer: " << question.Get_Answer_Text() << "\n";
            }
            else
            {
                cout << "Answer: (Not answered yet)\n";
            }
            cout << "-----------------------------------\n";
        }
    }

    void AnswerQuestion()
    {
        if (CurrentUser == nullptr)
        {
            cout << "Please log in to answer questions.\n";
            return;
        }
        int question_id;
        cout << "Enter the question ID you want to answer: ";
        cin >> question_id;
        for (Question &question : Questions)
        {
            if (question.Get_Question_Id() == question_id && question.Get_To_User_Id() == CurrentUser->Get_User_Id())
            {
                if (!question.Get_Answer_Text().empty() && question.Get_Answer_Text() != "NOT_ANSWERED_YET")
                {
                    cout << "Warning: Already answered. Answer will be updated.\n";
                }
                string answer_text;
                cout << "Enter your answer: ";
                cin.ignore();
                getline(cin, answer_text);
                question.Set_Answer(answer_text);
                cout << "Answer submitted successfully!\n";
                return;
            }
        }
        cout << "Question not found or you are not authorized to answer it.\n";
    }

    void DeleteQuestion()
    {
        if (CurrentUser == nullptr)
        {
            cout << "Please log in to delete questions.\n";
            return;
        }
        int question_id;
        cout << "Enter the question ID you want to delete: ";
        cin >> question_id;
        bool Delete = false;
        for (const Question &question : Questions)
        {
            if (question.Get_Question_Id() == question_id && question.Get_From_User_Id() == CurrentUser->Get_User_Id())
            {
                Delete = true;
                break;
            }
        }
        if (!Delete)
        {
            cout << "Question not found or you are not authorized to delete it.\n";
            return;
        }
        vector<Question> keepQuestions;
        for (const Question &question : Questions)
        {
            if (question.Get_Question_Id() == question_id || question.Get_Parent_Question_Id() == question_id)
            {
                continue;
            }
            keepQuestions.push_back(question);
        }
        Questions = keepQuestions;
        cout << "Question and its sub-questions deleted successfully!\n";
    }
    void AskQuestion()
    {
        if (CurrentUser == nullptr)
        {
            cout << "Please log in to ask questions.\n";
            return;
        }
        int to_user_id;
        cout << "Enter the user ID you want to ask a question to or -1 to cancel: ";
        cin >> to_user_id;
        if (to_user_id == -1)
        {
            cout << "Question ask cancelled.\n";
            return;
        }
        bool UserExists = false;
        bool AllowAnonymous = true;
        for (const User &user : Users)
        {
            if (user.Get_User_Id() == to_user_id)
            {
                UserExists = true;
                AllowAnonymous = user.Get_Allow_Anonymous_Questions();
                break;
            }
        }
        if (!UserExists)
        {
            cout << "User not found.\n";
            return;
        }
        int parent_question_id = -1;
        cout << "For thread enter question ID or -1 for new question: ";
        cin >> parent_question_id;
        if (parent_question_id != -1)
        {
            bool ParentExists = false;
            for (const Question &question : Questions)
            {
                if (question.Get_Question_Id() == parent_question_id && question.Get_To_User_Id() == to_user_id)
                {
                    ParentExists = true;
                    break;
                }
            }
            if (!ParentExists)
            {
                cout << "Parent question not found or does not belong to the specified user.\n";
                return;
            }
        }
        bool is_anonymous = false;
        if (AllowAnonymous)
        {
            cout << "Do you want to ask anonymously? (1 for Yes, 0 for No): ";
            cin >> is_anonymous;
        }
        else
        {
            cout << "This user does not allow anonymous questions. Your question will be sent with your username.\n";
        }
        string question_text;
        cout << "Enter your question: ";
        cin.ignore();
        getline(cin, question_text);
        LastQuestionId++;
        int new_question_id = LastQuestionId;
        Question newQuestion(new_question_id, parent_question_id, CurrentUser->Get_User_Id(), to_user_id, is_anonymous, question_text);
        Questions.push_back(newQuestion);
        cout << "Question asked successfully!\n";
    }

    void ListUsers()
    {
        if (CurrentUser == nullptr)
        {
            cout << "Please log in to view the system users.\n";
            return;
        }
        cout << "List of users in the system:\n";
        for (const User &user : Users)
        {
            cout << "ID: " << user.Get_User_Id() << "\n";
            cout << "Name: " << user.Get_User_Name() << "\n";
        }
        cout << "-----------------------------------\n";
    }

    void AccessMenu()
    {
        int choice;
        cout << "1. Login\n";
        cout << "2. Sign Up\n";
        cout << "Enter choice: ";
        cin >> choice;
        if (choice == 1) DoLogin();
        else if (choice == 2) DoSignUp();
    }

    void Menu()
    {
        if (GetCurrentUser() == nullptr)
        {
            cout << "Please log in to access the menu.\n";
            return;
        }
        int choice;
        do
        {
            cout << "\n ------ AskMe! Menu ------\n";
            cout << "1. View questions asked to me\n";
            cout << "2. View questions I asked\n";
            cout << "3. Answer a question\n";
            cout << "4. Delete a question I asked\n";
            cout << "5. Ask a question\n";
            cout << "6. List all users\n";
            cout << "7. Logout\n";
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice)
            {
            case 1:
                PrintQuestionsToMe();
                break;
            case 2:
                PrintQuestionsFromMe();
                break;
            case 3:
                AnswerQuestion();
                break;
            case 4:
                DeleteQuestion();
                break;
            case 5:
                AskQuestion();
                break;
            case 6:
                ListUsers();
                break;
            case 7:
                DoLogout();
                break;
            default:
                cout << "Invalid choice! Please select a valid option.\n";
                break;
            }
        } while (choice != 7);
    }
};

int main()
{
    AskMeSystem system;
    while (true)
    {
        if (system.GetCurrentUser() == nullptr)
        {
            system.AccessMenu();
        }
        else {
            system.Menu();
        }
    }
    return 0;
}