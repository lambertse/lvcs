// #include <gtest/gtest.h>
//
// #include <ctime>
// #include <memory>
// #include <string>
// #include <vector>
//
// #include "lvcs/Commit.h"
// #include "lvcs/User.h"
//
// namespace {
//
// using lvcs::Commit;
// using lvcs::User;
// // If Bytes is not std::string in your codebase, adjust this alias accordingly.
// // The class streams Bytes into ostreams and accepts it from strings, so it's
// // likely std::string.
// using Bytes = std::string;
//
// TEST(CommitTest, SerializeCommit_FormatsContentDeterministically) {
//   auto author = std::make_shared<User>("Alice", "alice@example.com");
//   auto committer = std::make_shared<User>("Bob", "bob@example.com");
//
//   const Bytes tree = "0123456789abcdef0123456789abcdef01234567";
//   const std::vector<Bytes> parents = {
//       "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
//       "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb"};
//   const std::string title = "Add feature X";
//   const std::string message =
//       "Body line 1\nBody line 2";  // no trailing '\n' here
//
//   // Fixed timestamp for deterministic test
//   const time_t ts =
//       static_cast<time_t>(1710000000);  // 2024-03-09 16:00:00 UTC (example)
//
//   Commit c(author, committer, title, message, tree, parents, ts);
//
//   // Expected exact serialization format:
//   // tree <tree>\n
//   // parent <parent>\n (repeated for each parent in order)
//   // author <name> <email> <ts>\n
//   // committer <name> <email> <ts>\n
//   // \n
//   // <title>\n
//   // \n
//   // <message>\n
//   const std::string expected = "tree " + tree +
//                                "\n"
//                                "parent " +
//                                parents[0] +
//                                "\n"
//                                "parent " +
//                                parents[1] +
//                                "\n"
//                                "author Alice <alice@example.com> " +
//                                std::to_string(ts) +
//                                "\n"
//                                "committer Bob <bob@example.com> " +
//                                std::to_string(ts) +
//                                "\n"
//                                "\n" +
//                                title + "\n\n" + message + "\n";
//
//   EXPECT_EQ(c.serializeCommit(), expected);
//   EXPECT_EQ(c.getAuthor()->getName(), "Alice");
//   EXPECT_EQ(c.getAuthor()->getEmail(), "alice@example.com");
//   EXPECT_EQ(c.getCommitter()->getName(), "Bob");
//   EXPECT_EQ(c.getCommitter()->getEmail(), "bob@example.com");
//   EXPECT_EQ(c.getTitle(), title);
//   EXPECT_EQ(c.getMessage(), message);
//   EXPECT_EQ(c.getTreeHash(), tree);
//   ASSERT_EQ(c.getParentHashes().size(), parents.size());
//   EXPECT_EQ(c.getParentHashes()[0], parents[0]);
//   EXPECT_EQ(c.getParentHashes()[1], parents[1]);
//   EXPECT_EQ(c.getTimeStamp(), ts);
// }
//
// TEST(CommitTest, ConstructorSetsNowWhenTimestampZero) {
//   auto author = std::make_shared<User>("Alice", "alice@example.com");
//   auto committer = std::make_shared<User>("Bob", "bob@example.com");
//
//   const Bytes tree = "0123456789abcdef0123456789abcdef01234567";
//   const std::vector<Bytes> parents = {};
//   const std::string title = "Title";
//   const std::string message = "Message";
//
//   const time_t before = std::time(nullptr);
//   Commit c(author, committer, title, message, tree, parents, 0 /*ts*/);
//   const time_t after = std::time(nullptr);
//
//   // timeStamp_ should be set to "now", i.e., within [before, after]
//   const time_t ts = c.getTimeStamp();
//   EXPECT_LE(before, ts);
//   EXPECT_LE(ts, after);
// }
//
// TEST(CommitTest, FromContent_ParsesAllFields) {
//   // Build a canonical commit content block with two parents.
//   const time_t ts = static_cast<time_t>(1710000000);
//   const Bytes tree = "0123456789abcdef0123456789abcdef01234567";
//   const std::vector<Bytes> parents = {
//       "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
//       "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb"};
//   const std::string title = "Add feature X";
//   const std::string message = "Body line 1\nBody line 2";  // no trailing '\n'
//
//   const std::string content = "tree " + tree +
//                               "\n"
//                               "parent " +
//                               parents[0] +
//                               "\n"
//                               "parent " +
//                               parents[1] +
//                               "\n"
//                               "author Alice <alice@example.com> " +
//                               std::to_string(ts) +
//                               "\n"
//                               "committer Bob <bob@example.com> " +
//                               std::to_string(ts) +
//                               "\n"
//                               "\n" +
//                               title + "\n\n" + message + "\n";
//
//   Commit parsed = Commit::fromContent(content);
//
//   // Author / committer
//   ASSERT_NE(parsed.getAuthor(), nullptr);
//   ASSERT_NE(parsed.getCommitter(), nullptr);
//   EXPECT_EQ(parsed.getAuthor()->getName(), "Alice");
//   EXPECT_EQ(parsed.getAuthor()->getEmail(), "alice@example.com");
//   EXPECT_EQ(parsed.getCommitter()->getName(), "Bob");
//   EXPECT_EQ(parsed.getCommitter()->getEmail(), "bob@example.com");
//
//   // Tree & parents
//   EXPECT_EQ(parsed.getTreeHash(), tree);
//   ASSERT_EQ(parsed.getParentHashes().size(), parents.size());
//   EXPECT_EQ(parsed.getParentHashes()[0], parents[0]);
//   EXPECT_EQ(parsed.getParentHashes()[1], parents[1]);
//
//   // Title & message
//   EXPECT_EQ(parsed.getTitle(), title);
//   EXPECT_EQ(parsed.getMessage(), message);
// }
//
// TEST(CommitTest, SerializeAndParse_RoundTripWithoutParents) {
//   auto author = std::make_shared<User>("Alice", "alice@example.com");
//   auto committer = std::make_shared<User>("Bob", "bob@example.com");
//
//   const Bytes tree = "0123456789abcdef0123456789abcdef01234567";
//   const std::vector<Bytes> parents = {};  // no parents
//   const std::string title = "Initial commit";
//   const std::string message = "";  // empty body
//   const time_t ts = static_cast<time_t>(1700000000);
//
//   Commit original(author, committer, title, message, tree, parents, ts);
//   const std::string content = original.serializeCommit();
//
//   Commit parsed = Commit::fromContent(content);
//
//   EXPECT_EQ(parsed.getAuthor()->getName(), "Alice");
//   EXPECT_EQ(parsed.getAuthor()->getEmail(), "alice@example.com");
//   EXPECT_EQ(parsed.getCommitter()->getName(), "Bob");
//   EXPECT_EQ(parsed.getCommitter()->getEmail(), "bob@example.com");
//   EXPECT_EQ(parsed.getTreeHash(), tree);
//   EXPECT_TRUE(parsed.getParentHashes().empty());
//   EXPECT_EQ(parsed.getTitle(), title);
//   EXPECT_EQ(parsed.getMessage(), message);
//   // See note in previous test regarding timestamp behavior.
// }
//

