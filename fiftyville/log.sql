-- Keep a log of any SQL queries you execute as you solve the mystery.

-- Who the thief is, What city the thief escaped to, and who the thief's accompliece is who helped them escape.

-- See the police report of the crime.
SELECT * FROM crime_scene_reports WHERE description LIKE '%duck%';

-- Three witness present at the time, each of their transcripts metions bakery. See their interviews.
SELECT * FROM interviews WHERE transcript LIKE '%bakery%';

-- Ruth saw the thief flee by car within 10 minutes from the theft (10h15 - 10h25). 8 suspects (Vanessa, Barry, Iman, Sofia, Luca, Diana, Kelsey, Bruce)
-- Before he arrived at the bakery, Eugene recognized the thief at the ATM on Leggett Street drawing money. 8 suspects (Bruce, Diana, Brooke, Kenny, Iman, Luca, Taylor, Benista)
-- Raymond saw the thief calling accompliece for less than a minute. Accomplice bought passage for the earliest flight out of Fiftyville on the next day. 4 suspects (Sofia, Diana, Kelsey
-- Check bakery log of the mentioned time.
SELECT * FROM bakery_security_logs WHERE activity = 'exit' AND year = 2023 AND month = 7 AND day = 28 AND hour = 10 AND minute >= 15 AND minute <= 25;

-- bakery log returns 8 license plates leaving the parking lot at the time frame. Cross reference data with people table to see the list of suspects.
SELECT * FROM people WHERE license_plate IN (SELECT license_plate FROM bakery_security_logs WHERE activity = 'exit' AND year = 2023 AND month = 7 AND day = 28 AND hour = 10 AND minute >= 15 AND minute <= 25);

-- Check ATM (Leggett Street) data cross-referencing it with the list of suspects.
SELECT name, amount from people JOIN bank_accounts ON people.id = bank_accounts.person_id JOIN atm_transactions ON bank_accounts.account_number = atm_transactions.account_number
WHERE atm_location = 'Leggett Street' AND transaction_type = 'withdraw' AND year = 2023 AND month = 7 AND day = 28
AND license_plate IN (SELECT license_plate FROM bakery_security_logs WHERE activity = 'exit' AND year = 2023 AND month = 7 AND day = 28 AND hour = 10 AND minute >= 15 AND minute <= 25);
-- Only 4 suspects fits the conditions (Bruce, Diana, Iman and Luca)

-- Check phone calls to see who had conversations shorter than 1 minute on the day of the crime;
-- All phone calls that fit
SELECT id, caller, receiver FROM phone_calls WHERE year = 2023 AND month = 7 AND day = 28 AND duration <= 60
AND caller IN (SELECT phone_number FROM people WHERE phone_number IN (SELECT caller FROM phone_calls WHERE year = 2023 AND month = 7 AND day = 28 AND duration <= 60)
AND license_plate IN (SELECT license_plate FROM bakery_security_logs WHERE activity = 'exit' AND year = 2023 AND month = 7 AND day = 28 AND hour = 10 AND minute >= 15 AND minute <= 25));
-- Thief suspects
SELECT name FROM people WHERE phone_number
IN (SELECT caller FROM phone_calls WHERE year = 2023 AND month = 7 AND day = 28 AND duration <= 60
AND caller IN (SELECT phone_number FROM people WHERE phone_number IN (SELECT caller FROM phone_calls WHERE year = 2023 AND month = 7 AND day = 28 AND duration <= 60)
AND license_plate IN (SELECT license_plate FROM bakery_security_logs WHERE activity = 'exit' AND year = 2023 AND month = 7 AND day = 28 AND hour = 10 AND minute >= 15 AND minute <= 25)));
-- Accomplice suspects
SELECT name FROM people WHERE phone_number
IN (SELECT receiver FROM phone_calls WHERE year = 2023 AND month = 7 AND day = 28 AND duration <= 60
AND caller IN (SELECT phone_number FROM people WHERE phone_number IN (SELECT caller FROM phone_calls WHERE year = 2023 AND month = 7 AND day = 28 AND duration <= 60)
AND license_plate IN (SELECT license_plate FROM bakery_security_logs WHERE activity = 'exit' AND year = 2023 AND month = 7 AND day = 28 AND hour = 10 AND minute >= 15 AND minute <= 25)));

-- Cross referencing ATM, parking lot and phone data.
SELECT name from people WHERE id
IN (SELECT person_id FROM bank_accounts WHERE account_number IN (SELECT account_number FROM atm_transactions WHERE atm_location = 'Leggett Street' AND transaction_type = 'withdraw' AND year = 2023 AND month = 7 AND day = 28
AND license_plate IN (SELECT license_plate FROM bakery_security_logs WHERE activity = 'exit' AND year = 2023 AND month = 7 AND day = 28 AND hour = 10 AND minute >= 15 AND minute <= 25)
AND name IN (SELECT name FROM people WHERE phone_number IN (SELECT caller FROM phone_calls WHERE year = 2023 AND month = 7 AND day = 28 AND duration <= 60
AND caller IN (SELECT phone_number FROM people WHERE phone_number IN (SELECT caller FROM phone_calls WHERE year = 2023 AND month = 7 AND day = 28 AND duration <= 60)
AND license_plate IN (SELECT license_plate FROM bakery_security_logs WHERE activity = 'exit' AND year = 2023 AND month = 7 AND day = 28 AND hour = 10 AND minute >= 15 AND minute <= 25))))));

-- Identify destination, check erliest flight out of Fiftyville on July 29 2023
SELECT * FROM flights WHERE origin_airport_id = (SELECT id FROM airports WHERE city = 'Fiftyville') AND year = 2023 AND month = 7 AND day = 29 ORDER BY hour, minute LIMIT 1;
-- Flight id 36, destination airport id 4
SELECT * FROM airports WHERE id = 4;
SELECT name FROM people WHERE passport_number IN (SELECT passport_number FROM passengers WHERE flight_id = 36);
SELECT * FROM passengers WHERE flight_id = 36 AND passport_number = (SELECT passport_number FROM people WHERE name = 'Bruce');
-- Bruce fleed to New York City on board flight id 36

-- Finding his accomplice. Check phone calls.
SELECT name FROM people WHERE phone_number
IN (SELECT receiver FROM phone_calls WHERE year = 2023 AND month = 7 AND day = 28 AND duration <= 60
AND caller = (SELECT phone_number FROM people WHERE name = 'Bruce'));
