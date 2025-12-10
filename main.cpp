#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <ctime>
#include <cmath>
#include <stdexcept>
#include "include/Library.h"
#include "include/Book.h"
#include "include/Librarian.h"
#include "include/Member.h"
#include "include/Guest.h"

static void printMenu() {
	std::cout << "\n=== 图书馆管理系统 菜单 ===\n";
	std::cout << "1. 添加图书\n";
	std::cout << "2. 查看所有图书\n";
	std::cout << "3. 删除图书\n";
	std::cout << "4. 注册会员\n";
	std::cout << "5. 删除会员\n";
	std::cout << "6. 借阅图书\n";
	std::cout << "7. 归还图书\n";
	std::cout << "8. 搜索图书 (按书名/作者/类型)\n";
	std::cout << "9. 显示所有已借图书及归还日期\n";
	std::cout << "10. 保存数据\n";
	std::cout << "11. 加载数据\n";
	std::cout << "12. 设置逾期罚款（每天地币）\n";
	std::cout << "0. 退出\n";
}

static std::string readLine(const std::string &prompt) {
	std::cout << prompt;
	std::string s;
	std::getline(std::cin, s);
	return s;
}

static std::string readNonEmptyLine(const std::string &prompt) {
	std::string s = readLine(prompt);
	if (s.empty()) throw std::runtime_error("无输入");
	return s;
}

static int readInt(const std::string &prompt) {
	std::string s = readNonEmptyLine(prompt);
	try {
		return std::stoi(s);
	} catch (...) {
		throw std::runtime_error("无效数字输入");
	}
}

int main() {
	Library lib;
	std::cout << "欢迎使用图书馆管理系统。请选择入口：\n";

	const std::string adminPassword = "shurui123";

	while (true) {
		std::cout << "\n入口: (1) 管理员 (2) 会员 (3) 访客 (0) 退出\n";
		std::string entry = readLine("选择入口: ");
		if (entry == "0") break;

		if (entry == "1") {
			try {
				std::string pw = readNonEmptyLine("请输入管理员密码: ");
				if (pw != adminPassword) { std::cout << "密码错误，返回入口。\n"; continue; }
			} catch (const std::runtime_error &e) {
				std::cout << "警告: " << e.what() << "\n";
				continue;
			}

			// admin menu
			while (true) {
				std::cout << "\n--- 管理员菜单 ---\n";
				std::cout << "1. 添加图书\n2. 查看所有图书\n3. 删除图书\n4. 查看所有会员\n5. 删除会员\n6. 搜索图书\n7. 显示所有已借图书及归还日期\n8. 保存数据\n9. 加载数据\n10. 设置逾期罚款\n11. 设置借阅期限（天）\n0. 返回入口\n";
				std::string a = readLine("选择: ");
				if (a == "0") break;
				if (a == "1") {
					try {
						int id = readInt("图书 id: ");
						std::string title = readNonEmptyLine("书名: ");
						std::string author = readNonEmptyLine("作者: ");
						std::string cat = readNonEmptyLine("类型/分类: ");
						int copies = readInt("副本数: ");
						if (lib.addBook(Book(id, title, author, cat, copies))) std::cout << "添加成功\n"; else std::cout << "添加失败\n";
					} catch (const std::runtime_error &e) { std::cout << "警告: " << e.what() << "\n"; }
				} else if (a == "2") { lib.listAllBooks(); }
				else if (a == "4") {
					auto members = lib.listMembers();
					if (members.empty()) {
						std::cout << "无会员\n";
					} else {
						std::cout << "ID\t姓名\tEmail\n";
						for (auto &m : members) std::cout << m->id() << '\t' << m->name() << '\t' << m->email() << "\n";
					}
				} else if (a == "5") {
					try { int id = readInt("要删除的会员 id: "); if (lib.removeUser(id)) std::cout << "删除成功\n"; else std::cout << "删除失败（不存在或有未归还图书）\n"; }
					catch (const std::runtime_error &e) { std::cout << "警告: " << e.what() << "\n"; }
				} else if (a == "6") {
					try {
						std::cout << "按 (1) 书名 (2) 作者 (3) 类型: ";
						std::string sub = readNonEmptyLine("");
						std::string kw = readNonEmptyLine("关键字: ");
						std::vector<Book> res;
						if (sub == "1") res = lib.searchByTitle(kw);
						else if (sub == "2") res = lib.searchByAuthor(kw);
						else res = lib.searchByCategory(kw);
						if (res.empty()) {
							std::cout << "未查询到该图书的信息\n";
						} else {
							std::cout << "ID\t书名\t作者\t类型\t可用/总数\n";
							for (auto &b : res) std::cout << b.id() << '\t' << b.title() << '\t' << b.author() << '\t' << b.category() << '\t' << b.availableCopies() << '/' << b.totalCopies() << "\n";
						}
					} catch (const std::runtime_error &e) { std::cout << "警告: " << e.what() << "\n"; }
				} else if (a == "7") {
					auto recs = lib.listBorrowed();
					if (recs.empty()) std::cout << "当前没有借出书籍\n";
					else {
						for (const auto &r : recs) {
							std::time_t due = r.dueTime;
							std::tm tm{};
							localtime_s(&tm, &due);
							char buf[64]; std::strftime(buf, sizeof(buf), "%Y-%m-%d", &tm);
							std::cout << "书 id=" << r.bookId << " 借出者 id=" << r.memberId << " 到期: " << buf;
							auto now = std::time(nullptr);
							if (now > r.dueTime) {
								long days = (long)std::ceil(double(now - r.dueTime) / 86400.0);
								std::cout << " (逾期 " << days << " 天, 罚款: " << (days * lib.finePerDay()) << ")";
							}
							std::cout << "\n";
						}
					}
				} else if (a == "8") { if (lib.save("data")) std::cout << "保存成功\n"; else std::cout << "保存失败\n"; }
				else if (a == "9") { if (lib.load("data")) std::cout << "加载成功\n"; else std::cout << "加载失败\n"; }
				else if (a == "10") {
					try {
						std::string s = readNonEmptyLine("请输入每逾期一天罚款数值: ");
						double v = std::stod(s);
						lib.setFinePerDay(v);
						std::cout << "设置完成\n";
					} catch (const std::runtime_error &e) { std::cout << "警告: " << e.what() << "\n"; }
					catch (...) { std::cout << "警告: 无效数字输入\n"; }
				}
					else if (a == "11") {
						try {
							int days = readInt("请输入借阅期限（天）: ");
							if (days <= 0) { std::cout << "警告: 借阅期限必须大于0\n"; }
							else {
								lib.setLoanDays(days);
								std::cout << "设置完成，当前借阅期限为 " << lib.loanDays() << " 天\n";
							}
						} catch (const std::runtime_error &e) { std::cout << "警告: " << e.what() << "\n"; }
						catch (...) { std::cout << "警告: 无效数字输入\n"; }
					}
				else std::cout << "未知选项\n";
			}

		} else if (entry == "2") {
			// member entry: login or register
			while (true) {
				std::cout << "\n--- 会员入口 ---\n1. 登录 2. 注册 0. 返回\n";
				std::string mm = readLine("选择: ");
				if (mm == "0") break;
				if (mm == "2") {
					try {
						int id = readInt("会员 id: ");
						std::string name = readNonEmptyLine("姓名: ");
						std::string email = readNonEmptyLine("email: ");
						std::string pw = readNonEmptyLine("设置密码: ");
						if (lib.addUser(std::make_shared<Member>(name, id, email, pw))) std::cout << "注册成功，请使用登录进入。\n"; else std::cout << "注册失败（id 可能已存在）\n";
					} catch (const std::runtime_error &e) { std::cout << "警告: " << e.what() << "\n"; }
				} else if (mm == "1") {
					try {
						int id = readInt("请输入会员 id 登录: ");
						auto user = lib.getUser(id);
						if (!user || user->role() != "Member") { std::cout << "未找到会员，请先注册或以访客身份浏览。\n"; continue; }
						// verify password
						Member *muser = dynamic_cast<Member*>(user.get());
						if (!muser) { std::cout << "未找到会员或类型不匹配。\n"; continue; }
						try {
							std::string pw = readNonEmptyLine("请输入密码: ");
							if (!muser->checkPassword(pw)) { std::cout << "登录失败：密码错误。\n"; continue; }
						} catch (const std::runtime_error &e) { std::cout << "警告: " << e.what() << "\n"; continue; }

						// member menu
						while (true) {
							std::cout << "\n--- 会员菜单 (id=" << id << ") ---\n";
							std::cout << "1. 查看所有图书 2. 借阅图书 3. 归还图书 4. 搜索图书 5. 显示我的借阅与到期日 0. 登出\n";
							std::string mop = readLine("选择: ");
							if (mop == "0") break;
							if (mop == "1") lib.listAllBooks();
							else if (mop == "2") {
								try {
									int bid = readInt("图书 id: ");
									auto res = lib.borrowBook(id, bid);
									std::cout << res.second << "\n";
								} catch (const std::runtime_error &e) { std::cout << "警告: " << e.what() << "\n"; }
							} else if (mop == "3") {
								try {
									int bid = readInt("图书 id: ");
									auto res = lib.returnBook(id, bid);
									std::cout << res.second << "\n";
								} catch (const std::runtime_error &e) { std::cout << "警告: " << e.what() << "\n"; }
							} else if (mop == "4") {
								try {
									std::cout << "按 (1) 书名 (2) 作者 (3) 类型: "; std::string sub = readNonEmptyLine(""); std::string kw = readNonEmptyLine("关键字: "); std::vector<Book> res;
										if (sub=="1") res = lib.searchByTitle(kw); else if (sub=="2") res = lib.searchByAuthor(kw); else res = lib.searchByCategory(kw);
										if (res.empty()) { std::cout << "未查询到该图书的信息\n"; }
										else {
											std::cout << "ID\t书名\t作者\t类型\t可用/总数\n";
											for (auto &b:res) std::cout<<b.id()<<'\t'<<b.title()<<'\t'<<b.author()<<'\t'<<b.category()<<'\t'<<b.availableCopies()<<'/'<<b.totalCopies()<<"\n";
										}
								} catch (const std::runtime_error &e) { std::cout << "警告: " << e.what() << "\n"; }
							} else if (mop == "5") {
								bool any=false;
								for (const auto &r : lib.listBorrowed()) {
									if (r.memberId == id) {
										any=true;
										std::time_t due=r.dueTime;
										std::tm tm{};
										localtime_s(&tm,&due);
										char buf[64];
										std::strftime(buf,sizeof(buf),"%Y-%m-%d",&tm);
										std::cout<<"书 id="<<r.bookId<<" 到期="<<buf;
										auto now=std::time(nullptr);
										if (now>r.dueTime){ long days=(long)std::ceil(double(now-r.dueTime)/86400.0); std::cout<<" (逾期 "<<days<<" 天, 罚款: "<<(days*lib.finePerDay())<<")"; }
										std::cout<<"\n";
									}
								}
								if (!any) std::cout<<"你当前没有借阅记录\n";
							} else std::cout<<"未知选项\n";
						}
					} catch (const std::runtime_error &e) { std::cout << "警告: " << e.what() << "\n"; }
				} else {
					std::cout << "未知选项\n";
				}
			}

		} else if (entry == "3") {
			// guest
			std::cout << "以访客身份登录。\n";
			while (true) {
				std::cout << "\n--- 访客菜单 ---\n1. 查看所有图书 2. 搜索图书  0. 返回\n";
				std::string g = readLine("选择: ");
				if (g=="0") break;
				if (g=="1") {
					lib.listAllBooks();
				} else if (g=="2") {
					try {
						std::cout << "按 (1) 书名 (2) 作者 (3) 类型: "; std::string sub = readNonEmptyLine(""); std::string kw = readNonEmptyLine("关键字: "); std::vector<Book> res;
						if (sub=="1") res = lib.searchByTitle(kw); else if (sub=="2") res = lib.searchByAuthor(kw); else res = lib.searchByCategory(kw);
						if (res.empty()) { std::cout << "未查询到该图书的信息\n"; }
						else {
							std::cout << "ID\t书名\t作者\t类型\t可用/总数\n";
							for (auto &b:res) std::cout<<b.id()<<'\t'<<b.title()<<'\t'<<b.author()<<'\t'<<b.category()<<'\t'<<b.availableCopies()<<'/'<<b.totalCopies()<<"\n";
						}
					} catch (const std::runtime_error &e) { std::cout << "警告: " << e.what() << "\n"; }
				// } else if (g=="3") {
				// 	auto recs = lib.listBorrowed();
				// 	if (recs.empty()) std::cout << "当前没有借出书籍\n";
				// 	else for (const auto &r:recs) {
				// 		std::time_t due=r.dueTime; std::tm tm{}; localtime_s(&tm,&due); char buf[64]; std::strftime(buf,sizeof(buf),"%Y-%m-%d",&tm);
				// 		std::cout<<"书 id="<<r.bookId<<" 借出者 id="<<r.memberId<<" 到期: "<<buf;
				// 		auto now=std::time(nullptr);
				// 		if (now>r.dueTime){ long days=(long)std::ceil(double(now-r.dueTime)/86400.0); std::cout<<" (逾期 "<<days<<" 天, 罚款: "<<(days*lib.finePerDay())<<")"; }
				// 		std::cout<<"\n";
				// 	}
				} else std::cout<<"未知选项\n";
			}
		} else {
			std::cout << "未知入口\n";
		}
	}

	std::cout << "退出系统。若需保存数据，请下次以管理员身份保存。\n";
	return 0;
}
