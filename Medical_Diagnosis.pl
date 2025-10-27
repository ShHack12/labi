:- use_module(library(http/thread_httpd)).
:- use_module(library(http/http_dispatch)).
:- use_module(library(http/http_parameters)).
:- use_module(library(http/html_write)).

% Start the HTTP server on specified port
server(Port) :-
    http_server(http_dispatch, [port(Port)]).

% Restart server (stops first if already running)
restart_server(Port) :-
    catch(http_stop_server(Port, []), _, true),
    server(Port).

% Register HTTP handler for root path '/'
:- http_handler(root(.), home_page, []).

% List of symptoms (internal name and label)
symptom(fatigue, 'Fatigue').
symptom(unexplained_weight_loss, 'Unexplained Weight Loss').
symptom(persistent_pain, 'Persistent Pain').
symptom(lump_or_thickening, 'Lump or Thickening').
symptom(changes_in_skin, 'Changes in Skin').
symptom(persistent_cough, 'Persistent Cough').
symptom(blood_in_urine, 'Blood in Urine').
symptom(frequent_urination, 'Frequent Urination').
symptom(difficulty_swallowing, 'Difficulty Swallowing').
symptom(severe_headache, 'Severe Headache').
symptom(vision_problems, 'Vision Problems').
symptom(excessive_thirst, 'Excessive Thirst').

% Home page handler
home_page(Request) :-
    findall(Symptom, symptom(Symptom, _), Symptoms),
    get_symptom_values(Symptoms, Request, SymptomValues),

    retractall(symptom_present(_)),
    assert_symptoms(SymptomValues),

    ( diagnosis(D) -> Diagnosis = D
    ; Diagnosis = 'No disease matched your selected symptoms'
    ),

    reply_html_page(
        [title('Medical Diagnosis System')],
        [
            style('
                body { font-family: Arial, sans-serif; margin: 2em; background-color: #f9f9f9; }
                h1 { color: #2c3e50; }
                form { background: #ecf0f1; padding: 1em; border-radius: 8px; max-width: 500px; }
                input[type=checkbox] { margin-right: 0.5em; }
                input[type=submit] { margin-top: 1em; padding: 0.5em 1em; background-color: #3498db; color: white; border: none; border-radius: 4px; }
                input[type=submit]:hover { background-color: #2980b9; cursor: pointer; }
                p, label { font-size: 1.1em; }
                .diagnosis { margin-top: 1em; padding: 1em; background: #dfe6e9; border-radius: 6px; max-width: 500px; }
            '),
            h1('Medical Diagnosis for Various Diseases'),
            form([method(get), action('/')],
                [
                    \generate_form(Symptoms),
                    p(input([type(submit), value('Diagnose')]))
                ]),
            div(class(diagnosis),
                [
                    h2('Diagnosis:'),
                    p(Diagnosis),
                    h3('Advice:'),
                    p(\generate_advice(Diagnosis))
                ])
        ]
    ).

% Get symptom values from HTTP parameters
get_symptom_values([], _, []).
get_symptom_values([S|Ss], Request, [S-Value|Rest]) :-
    ParamSpec =.. [S, ValueStr, [optional(true), default(no)]],
    http_parameters(Request, [ParamSpec]),
    (ValueStr == yes -> Value = yes ; Value = no),
    get_symptom_values(Ss, Request, Rest).

% Assert symptoms marked as present
assert_symptoms([]).
assert_symptoms([Symptom-yes | Rest]) :-
    assertz(symptom_present(Symptom)),
    assert_symptoms(Rest).
assert_symptoms([_Symptom-no | Rest]) :-
    assert_symptoms(Rest).

% Diagnosis rules for various diseases
diagnosis('Possible Leukemia') :-
    symptom_present(fatigue),
    symptom_present(unexplained_weight_loss),
    symptom_present(persistent_pain).

diagnosis('Possible Breast Cancer') :-
    symptom_present(lump_or_thickening),
    symptom_present(changes_in_skin).

diagnosis('Possible Lung Cancer') :-
    symptom_present(persistent_cough),
    symptom_present(unexplained_weight_loss).

diagnosis('Possible Bladder Cancer') :-
    symptom_present(blood_in_urine),
    symptom_present(frequent_urination).

diagnosis('Possible Esophageal Cancer') :-
    symptom_present(difficulty_swallowing),
    symptom_present(unexplained_weight_loss).

diagnosis('Possible Brain Tumor') :-
    symptom_present(severe_headache),
    symptom_present(vision_problems).

diagnosis('Possible Diabetes') :-
    symptom_present(excessive_thirst),
    symptom_present(frequent_urination),
    symptom_present(fatigue).

% Advice based on diagnosis
generate_advice('Possible Leukemia') -->
    html('Seek immediate medical consultation and blood tests.').

generate_advice('Possible Breast Cancer') -->
    html('Schedule a mammogram and see an oncologist.').

generate_advice('Possible Lung Cancer') -->
    html('Avoid smoking and get a chest X-ray and specialist consultation.').

generate_advice('Possible Bladder Cancer') -->
    html('Consult a urologist and undergo urine tests.').

generate_advice('Possible Esophageal Cancer') -->
    html('See a gastroenterologist for endoscopy and biopsy.').

generate_advice('Possible Brain Tumor') -->
    html('Get an MRI scan and neurological evaluation.').

generate_advice('Possible Diabetes') -->
    html('Visit a physician for blood sugar tests and lifestyle advice.').

generate_advice('No disease matched your selected symptoms') -->
    html('No matching condition was found. Please consult a doctor for a professional medical opinion.').

generate_advice(_) -->
    html('Please consult a healthcare professional for a thorough examination.').

% Generate symptom checkboxes in the form
generate_form([]) --> [].
generate_form([Symptom|Rest]) -->
    {
        symptom(Symptom, Label),
        atom_string(Symptom, Name)  % convert atom to string for HTML form
    },
    html([
        input([type(checkbox), name=Name, value=yes]),
        label(Label),
        br([])
    ]),
    generate_form(Rest).
