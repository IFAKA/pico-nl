# the learning lines without the sentences of the exams: awk -f clean.awk data/dev.txt data/exam.txt data/train_*.txt
function plain(s) { s = tolower(s); gsub(/[^a-z0-9]+/, " ", s); gsub(/^ | $/, "", s); return s }
FILENAME ~ /train_/ { split($0, p, "|"); if (!(plain(p[2]) in seen)) print; next }
{ sub(/ => .*/, ""); seen[plain($0)] = 1 }
