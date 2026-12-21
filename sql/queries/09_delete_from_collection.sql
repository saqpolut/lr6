DELETE FROM collection
WHERE id = $1
RETURNING id, game_id;
