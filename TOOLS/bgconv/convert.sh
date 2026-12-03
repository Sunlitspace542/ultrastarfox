echo "======"
echo "Star Fox Background Maker 9000"
echo "Tool by Sunlit, version 1.2_l"
echo "======"

echo " "
echo "!!!!!!"
echo "Make sure you have installed the pillow library for Python first!!"
echo "!!!!!!"
echo " "

echo "Enter the input 512x512 PNG file prefix (without extension): "
read infile
echo "Enter the prefix for the output CGX/SCR/COL and CCR/PCR files: "
read outfile

echo " "
echo "======"
echo Converting BG PNG to proper format...
echo "======"
echo " "

python3 bin/pngformatter.py ${infile}.png

echo " "
echo "======"
echo "Running superfamiconv..."
echo "======"
echo " "

bin/superfamiconv convert -v -i ${infile}_tall.png -B 4 -Z \#00000000 -T 192 -p ${outfile}.pal -t ${outfile}.cgx -m ${outfile}.scr

rm -rf ${infile}_tall.png

echo " "
echo "======"
echo "PNG to CGX/SCR conversion complete."
echo "Ensure the tileset has 192 tiles or less, and the palette contains 111 colors or less."
echo "Look in the log above for text that says \"Created palette with...\" and \"Created tileset with...\""
echo "After verifying, press any key to create a .col format palette."
echo "======"
echo " "

read -n1 -r -p "Press any key to continue..." key

bin/palconv ${outfile}.pal ${outfile}.col

echo " "
echo "======"
echo "Palette conversion successful!"
echo "======"
echo " "

echo " "
echo "!!!!!!"
echo "If you ARE NOT using ultrastarfox 2.0+, press any key to create CCR/PCR LZW compressed versions of the CGX/SCR files."
echo " "
echo " "
echo "If you ARE using ultrastarfox 2.0+, you can now close this script. (press CTRL + C)"
echo "!!!!!!"

read -n1 -r -p "Press any key to continue..." key

bin/sf_crunch ${outfile}.cgx ${outfile}.ccr
bin/sf_crunch ${outfile}.scr ${outfile}.pcr

echo " "
echo "======"
echo "GFX crunch successful!"
echo "======"
echo " "

read -n1 -r -p "Press any key to continue..." key