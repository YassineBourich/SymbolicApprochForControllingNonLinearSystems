#include "ploting.hpp"

bool plot_trajectory(const std::vector<std::vector<float>>& t, const Regions& regions) {
    int n = t.size();

    // Open pipe to gnuplot
    FILE *gp = POPEN("gnuplot -persist", "w");
    if (!gp) {
        perror("_popen failed");
        return false;
    }
    printf("gnuplot opened\n");

    // Gnuplot commands
    fprintf(gp, "set title 'Trajectory with safety rectangle'\n");
    fprintf(gp, "set xlabel 'x'\n");
    fprintf(gp, "set ylabel 'y'\n");
    printf("commands assigned\n");

    // lock view window to [0,10]x[0,10]
    fprintf(gp, "set xrange [0:10]\n");
    fprintf(gp, "set yrange [0:10]\n");
    printf("axis fixed\n");

    // turn grid on
    fprintf(gp, "set grid\n");

    // draw regions
    std::pair<std::vector<float>, std::vector<float>> rect;
    for (size_t c = 0; c < regions.size(); c++) {
        rect = regions.get_rectangle(c);
        fprintf(gp, "set object %lld rect from %f,%f to %f,%f fc rgb '%s' fs solid 0.3\n", c+1, rect.first.at(0), rect.first.at(1), rect.second.at(0), rect.second.at(1), regions.get_color(c).c_str());
    }

    // plot trajectory points
    fprintf(gp, "plot '-' with linespoints title 'trajectory'\n");

    printf("sending data\n");
    // Send data points
    for (int i = 0; i < n; i++) {
        fprintf(gp, "%f %f\n", t.at(i).at(0), t.at(i).at(1));
    }

    // End of data
    fprintf(gp, "e\n");

    fflush(gp);
    PCLOSE(gp);

    return true;
}