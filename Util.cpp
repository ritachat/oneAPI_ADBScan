#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

class Point
{ 
  public:
    double x, y, z;
    int cluster_id;

    Point(double x, double y, double z, int cluster_id)
    {
      this->x = x;
      this->y = y;
      this->z = z;
      this->cluster_id = cluster_id;
    }
    Point(double x, double y, double z)
    {
      this->x = x;
      this->y = y;
      this->z = z;
      this->cluster_id = 0;
    }
};

Point calc_centroid(vector<Point> point_list)
{
    double total_x = 0;
    double total_y = 0;
    double total_z = 0;

    int num_pt = point_list.size();
    for (int i = 0; i< num_pt; i++ )
    {
        total_x += point_list[i].x;
        total_y += point_list[i].y;
        total_z += point_list[i].z;
    }

    return Point(total_x/(double)num_pt,total_y/(double)num_pt,total_z/(double)num_pt);
}

//Cluster class to represent a point cloud as a vector of points
class Cluster
{
  public:
    vector<Point> point_list;

    int size;
    int cluster_id;

    Cluster()
    {}
    void add_point(Point pt)
    {
        point_list.push_back(pt);
        this->size = point_list.size();
    }

    void print_list()
    {
        for (int i=0; i<point_list.size(); i++)
            std::cout <<" -- " << point_list[i].x <<" " << point_list[i].y << " " <<point_list[i].z <<" " <<point_list[i].cluster_id<< endl;
    }

    Point get_centroid()
    { //calculate centroid
        Point pt(calc_centroid(this->point_list));
        return (pt);
    }

};

//given a vector of point(x,y,z, cluster_id), return a vector of clusters
vector<Cluster> get_clusters(vector<Point> points_in_frame)  //input is a vector of points (x,y,z)
{  
    vector<Cluster> clusters; //emplty cluster, to be filled
    for (int i=0; i<points_in_frame.size(); i++) //for each input point
    {
        Point cur_point(points_in_frame[i].x, points_in_frame[i].y, points_in_frame[i].z, points_in_frame[i].cluster_id );
        int cluster_id = cur_point.cluster_id;
        //cout << "cur_point.cluster_id: " << cluster_id << endl;
        if ( cluster_id > 0) //valid cluster 
        {
            if ( clusters.size() == 0) //empty cluster list, first cluster in the frame
            {
                Cluster cur_cluster; //create first cluster in the frame
                cur_cluster.cluster_id = cluster_id;
                cur_cluster.add_point(cur_point);

                clusters.push_back(cur_cluster);
            }
            else //traverse the point_list to find same cluster number; if cluster found, append point to it 
            {
                bool cluster_nbr_found = false;
                for ( int j = 0; j < clusters.size(); j++ ) //for each cluster
                {
                    if (clusters[j].cluster_id == cluster_id) //cluster found
                    {
                        clusters[j].add_point(cur_point);
                        cluster_nbr_found = true;
                    }
                }
                if (cluster_nbr_found == false)
                {
                    Cluster cur_cluster; //create new cluster
                    cur_cluster.cluster_id = cluster_id;
                    cur_cluster.add_point(cur_point);

                    clusters.push_back(cur_cluster);
                }
            }
        }
    }
    return clusters;
}

vector<double> get_val_vec(string line, string delimiter)
{
    vector<double> vec1;
    int pos = 0;
    string token;
    while ((pos = line.find(delimiter)) != string::npos)
    {
        token = line.substr(0, pos);
        vec1.push_back(stod(token));
        line.erase(0, pos + delimiter.length());
    }
    //vec1.push_back(stod(token));

    return vec1;
}

//given a list of points, return bounding box
vector<Point> get_boundingbox(vector<Point> point_list)
{
    const double MAX_RANGE = 10000.0;
   //get min and max of each dimension
    double min_x =MAX_RANGE, max_x=-MAX_RANGE;
    double min_y=MAX_RANGE, max_y=-MAX_RANGE;
    double min_z=MAX_RANGE, max_z=-MAX_RANGE;

    int point_list_size = point_list.size();
    for (int i=0; i<point_list_size; i++)
    {
        if (point_list[i].x < min_x)
            min_x = point_list[i].x;
        if (point_list[i].y < min_y)
            min_y = point_list[i].y;
        if (point_list[i].z < min_z)
            min_z = point_list[i].z;

        if (point_list[i].x > max_x)
            max_x = point_list[i].x;
        if (point_list[i].y > max_y)
            max_y = point_list[i].y;
        if (point_list[i].z > max_z)
            max_z = point_list[i].z;
   }

   vector<Point> BB_pts; //bounding box corner points
   BB_pts.push_back(Point(min_x,max_y,min_z));
   BB_pts.push_back(Point(max_x,max_y,min_z));
   BB_pts.push_back(Point(max_x,min_y,min_z));
   BB_pts.push_back(Point(min_x,min_y,min_z));
   BB_pts.push_back(Point(min_x,max_y,max_z));
   BB_pts.push_back(Point(max_x,max_y,max_z));
   BB_pts.push_back(Point(max_x,min_y,max_z));
   BB_pts.push_back(Point(min_x,min_y,max_z));

   return BB_pts; 

}

int main(int argc, char *argv[])
{
    vector<Point> points_in_frame;

    string delimiter = " ";

    ifstream in_file("input.txt");
    //ifstream in_file(argv[1]);
    string str;

    string line;
    vector<double> vec1;

    int counter=0;
    while (getline(in_file, line))
    {
        //cout << line << endl;
        vector<double> vec1 = get_val_vec(line, delimiter);
        //cout <<"num: " << vec1.size() << endl;
        points_in_frame.push_back(Point(vec1[1], vec1[2], vec1[3], (int)vec1[4]));
        //cout << vec1[1] << " " << vec1[2] <<" "<< vec1[3] << " " << (int)vec1[4] << endl;
        counter ++;
    }
    cout <<"number of points: " << points_in_frame.size() << endl;
    vector<Cluster> clusters = get_clusters(points_in_frame);
    cout << "number of clusters:" << clusters.size() << endl;
    for (int i = 0; i<clusters.size(); i++)
    {
        cout << "cluster_id: " << clusters[i].cluster_id << " "<< clusters[i].size <<endl;
        //clusters[i].print_list();
        cout <<"centroid: " << clusters[i].get_centroid().x << " " <<  clusters[i].get_centroid().y 
           << " " << clusters[i].get_centroid().z << endl;
           
        vector<Point> BB_pts = get_boundingbox(clusters[i].point_list);
        cout << "bounding box corner points:"  <<endl;
        for (int j=0; j<BB_pts.size(); j++)
            cout << BB_pts[j].x <<" "<< BB_pts[j].y <<" "<< BB_pts[j].z<< endl;
    }
}