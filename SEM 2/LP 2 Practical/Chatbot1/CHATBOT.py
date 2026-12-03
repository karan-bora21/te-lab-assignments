import json
from difflib import get_close_matches

def load_knowledge_base(filename: str) -> dict:
    with open(filename, 'r') as file:
        data: dict = json.load(file)
    return data

def save_knowledge_base(filename: str, knowledge_base: dict):
    with open(filename, 'w') as file:
        json.dump(knowledge_base, file, indent = 2)

def find_best_match(user_question: str, questions: list[str]) -> str | None:
    matches: list = get_close_matches(user_question, questions, n = 1, cutoff = 0.6)
    if(matches):
        return matches[0] 
    else:
        return None
    
def get_answer(question: str, knowledge_base: dict, context: str) -> str | None:
    for q in knowledge_base[context]:
        if q["question"] == question:
            return q["answer"]

def chatbot():
    knowledge_base: dict = load_knowledge_base('knowledge_base.json')
    context = ""
    while True:
        user_input: str = input("You: ")
        question_list = []

        if(user_input == "quit"):
            break
        
        if "mobile" in user_input:
            context = "mobile"
        elif "refrigerator" in user_input:
            context = "refrigerator"

        for q in knowledge_base[context]:
            question_list.append(q["question"])

        question: str = find_best_match(user_input, question_list)

        if question == None:
            print("Bot: I am not aware about this")
            new_answer: str = input("Type the answer: ")
            new_question_answer: dict = {"question": user_input, "answer": new_answer}
            knowledge_base[context].append(new_question_answer)
            save_knowledge_base('knowledge_base.json', knowledge_base)
        else:
            answer: str = get_answer(question, knowledge_base, context)
            print(f'Bot: {answer}')

if __name__ == "__main__":
    chatbot()