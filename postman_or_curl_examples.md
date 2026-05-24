# Curl Examples

```bash
BASE_URL=http://localhost:8080
```

Register and capture token:

```bash
curl -sS -X POST "$BASE_URL/api/v1/auth/register" \
  -H 'Content-Type: application/json' \
  -d '{"login":"alex","first_name":"Alex","last_name":"Stone","email":"alex@example.test","password":"secret"}'
```

Login:

```bash
curl -sS -X POST "$BASE_URL/api/v1/auth/login" \
  -H 'Content-Type: application/json' \
  -d '{"login":"alex","password":"secret"}'
```

Create user through the variant endpoint:

```bash
curl -sS -X POST "$BASE_URL/api/v1/users" \
  -H 'Content-Type: application/json' \
  -d '{"login":"kate","first_name":"Kate","last_name":"Young","email":"kate@example.test","password":"secret"}'
```

Find user by login:

```bash
curl -sS "$BASE_URL/api/v1/users/by-login/alex"
```

Search users:

```bash
curl -sS "$BASE_URL/api/v1/users/search?first_name=Al&last_name=Sto"
```

Create exercise:

```bash
curl -sS -X POST "$BASE_URL/api/v1/exercises" \
  -H 'Content-Type: application/json' \
  -d '{"name":"Running","muscle_group":"legs","calories_per_hour":600}'
```

List exercises:

```bash
curl -sS "$BASE_URL/api/v1/exercises"
```

Create workout:

```bash
TOKEN=lab-token-from-login
USER_ID=1
curl -sS -X POST "$BASE_URL/api/v1/workouts" \
  -H "Authorization: Bearer $TOKEN" \
  -H 'Content-Type: application/json' \
  -d "{\"user_id\":$USER_ID,\"title\":\"Morning cardio\",\"started_at\":\"2026-05-24T08:00:00Z\",\"notes\":\"easy\"}"
```

Add exercise to workout:

```bash
WORKOUT_ID=1
EXERCISE_ID=1
curl -sS -X POST "$BASE_URL/api/v1/workouts/$WORKOUT_ID/exercises" \
  -H "Authorization: Bearer $TOKEN" \
  -H 'Content-Type: application/json' \
  -d "{\"exercise_id\":$EXERCISE_ID,\"duration_minutes\":30,\"sets\":0,\"reps\":0,\"weight_kg\":0,\"distance_km\":5}"
```

Workout history:

```bash
curl -sS "$BASE_URL/api/v1/users/$USER_ID/workouts" \
  -H "Authorization: Bearer $TOKEN"
```

Stats:

```bash
curl -sS "$BASE_URL/api/v1/users/$USER_ID/workout-stats?date_from=2026-05-01&date_to=2026-05-31" \
  -H "Authorization: Bearer $TOKEN"
```

Error examples:

```bash
curl -i -X POST "$BASE_URL/api/v1/auth/login" \
  -H 'Content-Type: application/json' \
  -d '{"login":"missing","password":"bad"}'

curl -i "$BASE_URL/api/v1/users/$USER_ID/workouts"
```

