#!/usr/bin/env bash
set -euo pipefail
for a in 0 269 497 828;do printf "file 'frames/ch%s.mp4'\n" "$a";done > list.txt
ffmpeg -v warning -nostdin -y -f concat -safe 0 -i list.txt -i score.wav -map 0:v:0 -map 1:a:0 -c:v copy -bsf:v h264_metadata=colour_primaries=1:transfer_characteristics=1:matrix_coefficients=1:video_full_range_flag=0 -video_track_timescale 60000 -c:a aac -ar 48000 -b:a 320k -movflags +faststart -metadata title=墨龙 "墨龙_4K60.mp4"
ffprobe -loglevel error -show_entries stream=codec_name,width,height,nb_frames,avg_frame_rate,sample_rate,channels,duration,start_time,color_space:format=size,duration -of json "墨龙_4K60.mp4"
