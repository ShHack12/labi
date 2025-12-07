/* --- Simple Medical Diagnosis Expert System --- */

/* Symptoms for diseases */
disease(flu) :-
    symptom(fever),
    symptom(cough),
    symptom(sore_throat),
    symptom(runny_nose).

disease(common_cold) :-
    symptom(runny_nose),
    symptom(sneezing),
    symptom(sore_throat).

disease(malaria) :-
    symptom(fever),
    symptom(chills),
    symptom(sweating),
    symptom(headache).

disease(typhoid) :-
    symptom(fever),
    symptom(abdominal_pain),
    symptom(fatigue),
    symptom(loss_of_appetite).

disease(covid19) :-
    symptom(fever),
    symptom(cough),
    symptom(loss_of_taste),
    symptom(loss_of_smell),
    symptom(breathing_difficulty).

/* Ask user for symptoms */
ask(S) :-
    format('Do you have ~w? (yes/no): ', [S]),
    read(Reply),
    (Reply == yes -> assert(symptom(S)) ; fail).

/* Main rule */
diagnose :-
    retractall(symptom(_)),
    write('--- Simple Medical Diagnosis Expert System ---'), nl,
    write('Answer the following questions with yes or no.'), nl, nl,
    (   disease(Disease)
    ->  format('You may have ~w.~n', [Disease])
    ;   write('Sorry, no matching disease found.'), nl).

/* Start program */
start :-
    diagnose,
    nl, write('Stay healthy and consult a doctor for confirmation!'), nl.