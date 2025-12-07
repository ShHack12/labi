/* --- Simple Medical Diagnosis Expert System --- */

/* Allow dynamic updates of symptoms */
:- dynamic symptom/1.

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

/* Main rule */
diagnose :-
    (   disease(Disease)
    ->  format('You may have ~w.~n', [Disease])
    ;   write('Sorry, no matching disease found.'), nl).






/*

Queries :

retractall(symptom(_)),
assert(symptom(fever)),
assert(symptom(cough)),
assert(symptom(runny_nose)),
assert(symptom(sore_throat)),
diagnose.




retractall(symptom(_)),
assert(symptom(fever)),
assert(symptom(cough)),
assert(symptom(loss_of_smell)),
assert(symptom(loss_of_taste)),
assert(symptom(breathing_difficulty)),
diagnose.






/*