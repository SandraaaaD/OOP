#include<iostream>
#include<cstring>

using namespace std;

/*
YOUR CODE HERE
DO NOT MODIFY THE FUNCTIONS BELOW!!!
*/

class Post
{
protected:
    string username;
    string content;
    bool hasPhoto;
    int likes;
public:
    Post(string username="", string content="", bool hasPhoto=0, int likes=0)
    {
        this->username=username;
        this->content=content;
        this->hasPhoto=hasPhoto;
        this->likes=likes;
    }

    virtual double popularity()=0;
    virtual void print()
    {
        cout << "Username: " << username << endl;
        cout << "Content: " << content << endl;
        if (hasPhoto) {
            cout << "With photo" << endl;
        } else {
            cout << "Without photo" << endl;
        }

        cout << "Likes: " << likes;
    }


    bool operator >= (Post & other) //na nivo na osnovnata za bilo koja
    {
        return popularity() >=other.popularity();  //const pazi
    }


    bool isHasPhoto() const {
        return hasPhoto;
    }


};

class FacebookPost :public Post
{
    int shares;
public:
    FacebookPost(const string &username="", const string &content="", bool hasPhoto=0, int likes=0, int shares=0) : Post(username,content,hasPhoto,likes)
    {
        this->shares=shares;
    }

    virtual double popularity()
    {
        double presmetka=likes*shares;
        if(hasPhoto)
            presmetka*=1.2;

        return presmetka;
    }



    virtual void print()
    {
        cout << "Facebook post" << endl;
        Post::print();
        cout << " Shares: " << shares << endl;
        cout << "Popularity: " << popularity() << endl;
    }
};


class TwitterPost :public Post
{
    int retweets;
    int replies;
public:
    TwitterPost(string username="", const string &content="", bool hasPhoto=0, int retweets=0, int replies=0, int shares=0) : Post(username,content,hasPhoto,likes)
    {
        this->retweets=retweets;
        this->replies=replies;
    }

    virtual double popularity()
    {
        double presmetka=likes*retweets*replies;

        if(hasPhoto)
            presmetka*=1.1;

        if(content.find("#crypto")>=0)
            presmetka*=1.2;

        return presmetka;
    }

    virtual void print()
    {
        cout << "Twitter post" << endl;
        Post::print();
        cout << " Retweets: " << retweets << " Replies: " << replies << endl;
        cout << "Popularity: " << popularity() << endl;
    }

};

double mostPopularPostWithPhoto(Post **posts, int n)
{

    int max_i=-1;
    int max_popularnost=-1; //ko ke mozhi da ne postoj ni edno odime so -1
    for(int i=0;i<n;i++)
    {
        if(posts[i]->isHasPhoto() && posts[i]->popularity()>max_popularnost)
        {
            max_popularnost=posts[i]->popularity();
            max_i=i;
        }
    }

    return max_popularnost;
}

Post * leastPopularTwitterPost(Post **posts, int n)
{
    double min_popularnost=-1;
    for(int i=0;i<n;i++)
    {
        TwitterPost * casted_t=dynamic_cast <TwitterPost *>(posts[i]);
        if(casted_t && casted_t->popularity()<)
    }
}

Post * leastPopularTwitterPostStefan(Post **posts, int n) {
    Post *leastPopular = nullptr;

    for (int i = 0; i < n; i++) {
        if (dynamic_cast<TwitterPost *>(posts[i])) {
            if (leastPopular == nullptr || posts[i]->popularity() < leastPopular->popularity()) {
                leastPopular = posts[i];
            }
        }
    }

    return leastPopular;

}


Post *readFbPost() {
    string username;
    string content;
    bool photo;
    int likes;
    int shares;
    cin.ignore();
    getline(std::cin, username);
    getline(std::cin, content);
    cin >> photo >> likes >> shares;
    return new FacebookPost(username, content, photo, likes, shares);
}

Post *readTwPost() {
    string username;
    string content;
    bool photo;
    int likes;
    int retweets;
    int replies;
    cin.ignore();
    getline(std::cin, username);
    getline(std::cin, content);
    cin >> photo >> likes >> retweets >> replies;
    return new TwitterPost(username, content, photo, likes, retweets, replies);
}

Post **readMultiplePosts(int *n) {

    cin >> *n;
    Post **posts = new Post *[*n];
    for (int i = 0; i < *n; i++) {
        int type;
        cin >> type;
        if (type == 1) {
            posts[i] = readFbPost();
        } else {
            posts[i] = readTwPost();
        }
    }
    return posts;
}

int main() {
    int testCase;

    cin >> testCase;

    if (testCase == 1) {
        cout << "Test FacebookPost" << endl;
        Post *post = readFbPost();
        cout << "Popularity: " << post->popularity() << endl;
        post->print();
    } else if (testCase == 2) {
        cout << "Test TwitterPost" << endl;
        Post *post = readTwPost();
        cout << "Popularity: " << post->popularity() << endl;
        post->print();
    } else if (testCase == 3) {
        cout << "Test operator >=" << endl;
        int n;
        Post **posts = readMultiplePosts(&n);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i != j) {
                    if ((*posts[i]) >= (*posts[j])) {
                        cout << i << " >= " << j << endl;
                    } else {
                        cout << i << " < " << j << endl;
                    }
                }
            }
        }
    } else {
        int n;
        Post **posts = readMultiplePosts(&n);
        for (int i = 0; i < n; i++) {
            posts[i]->print();
            cout << endl;
        }
        cout << "The most popular post with photo has a popularity of: " << mostPopularPostWithPhoto(posts, n) << endl;

        cout << "The least popular twitter post is: " << endl;
        Post * result = leastPopularTwitterPost(posts,n);
        if (result== nullptr){
            cout << "None";
        } else {
            result->print();
        }
    }

    return 0;
}