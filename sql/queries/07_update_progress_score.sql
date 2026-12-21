UPDATE collection
SET progress = $2,
    score = $3
WHERE id = $1
RETURNING id, game_id, progress, score;
