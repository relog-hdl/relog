#include "inliner.hpp"

#include <lib/io/source_file.hpp>

#include <util/string.hpp>

#include <rlc/constants.h>
#include <rlc/exit_codes.h>

#include <iostream>
#include <sstream>
#include <string>

#include <vector>

#include <memory>

#include "inliner.cl.h"

namespace relog::pipeline::inliner
{

Inliner::Inliner(Pipeline& pipeline, Decanter& decanter, std::ostream& out) : yyFlexLexer(pipeline.m_ssc.top()->getReadstream(), out), m_pl(pipeline), m_dctr(decanter), m_os(out)
{
	m_tab_size = m_pl.m_co.tab_size;

	using librelog::LocationReference;

	m_loc_head = std::make_shared<LocationReference>("");
	m_loc_body = std::make_shared<LocationReference>("");

	yypush_buffer_state(yy_create_buffer(m_pl.m_ssc.top()->getReadstream(), YY_BUF_SIZE));
	setupDecanter();

	std::string define_stmt;
	std::size_t pos;
	auto&& define_opts = m_pl.m_co.define_opts;
	for(auto&& it = define_opts.begin(); it != define_opts.end(); ++it)
	{
		std::string& definition = (*it).second;
		pos = definition.find('=', 0);
		definition.replace(pos, 1, " ");

		define_stmt = "`define ";
		define_stmt.append(definition);
		define_stmt.push_back('\n');

		pushString(define_stmt);
	}
}

int
Inliner::getNextToken()
{
	if(m_mark_eof)
	{
		m_mark_eof = false;
		return RELOG_INLINER_CNT;
	}

	return getNextToken_();
}

int
Inliner::yywrap()
{
	if(!m_streams.empty())
	{
		flow("popping macro buffer");

		yypop_buffer_state();
		m_streams.pop();

		// if macro exapnsion is complete, unlock location advance and jump to macro end
		if(m_streams.empty())
		{
			m_loc_head->advance_lock = false;
			syncBody();
			m_loc_head->step();
#if RELOG_CONFIG_INLINER_DEBUG_LOCATIONS
			m_loc_head->printout(std::cerr, "post-macro inliner head: ");
			m_loc_body->printout(std::cerr, "post-macro inliner body: ");
#endif
			m_mark_end_of_macro = true;

			// purposefully enter EOF rule to emit RELOG_INLINER_MACRO_END once
			return true;
		}

		// when macro streams are not empty on a yywrap() call,
		// there is always an underlying file that has not been fully read yet
		return false;
	}

	if(m_mark_tear_passthrough)
	{
		syncBody();

		// account for whitespace character left from comment removal
		m_loc_body->columns(-1);

		// purposefully enter EOF rule to emit RELOG_INLINER_TEAR_PASSTHROUGH once
		return true;
	}

	int dctr_token = m_dctr.getNextToken();

	if(dctr_token != RELOG_DECANTER_END)
	{
		m_loc_head->sync(m_pl.m_ssc.top()->m_loc_decanter_body);
		m_loc_head->step_back();
#if RELOG_CONFIG_INLINER_DEBUG_LOCATIONS
		m_loc_head->printout(std::cerr, "post-decanter-sync inliner head: ");
#endif

		if(dctr_token == RELOG_DECANTER_TEAR)
		{
			// mark RELOG_INLINER_TEAR_PASSTHROUGH for emittance
			// the next time yywrap is called
			m_mark_tear_passthrough = true;

			/* this is required because at this point decanter already sent the TEAR token,
			   but inliner did not yet process the text before the tear, and has to do that
			   before it can send the TEAR_PASSTHROUGH token                                 */
		}

		return false;
	}

	flow("popping source file");

	yypop_buffer_state();
	m_pl.m_ssc.pop();

	if(m_pl.m_ssc.empty())
	{
		return true;
	}
	else
	{
		yypush_buffer_state(yy_create_buffer(m_pl.m_ssc.top()->getReadstream(), YY_BUF_SIZE));
		setupDecanter();

		return false;
	}
}

void
Inliner::LexerError(const char* msg)
{
	// clang-format off
	m_pl.m_dq.emplace(
		m_loc_head,
		m_domain,
		relog::service::logging::LogLevel::ERROR,
		msg
	);
	// clang-format on
}

void
Inliner::syncBody()
{
	m_loc_body->sync(m_loc_head);
}

void
Inliner::setupDecanter()
{
	m_dctr.switch_streams(m_pl.m_ssc.top()->getFilestream(), m_pl.m_ssc.top()->getWritestream());
	m_dctr.setLocation(m_pl.m_ssc.top()->m_loc_decanter_head, m_pl.m_ssc.top()->m_loc_decanter_body);
	m_loc_head->sync(m_pl.m_ssc.top()->m_loc_decanter_body);
	m_loc_head->step_back();
#if RELOG_CONFIG_INLINER_DEBUG_LOCATIONS
	m_loc_head->printout(std::cerr, "post-decanter-setup inliner head: ");
#endif
}

void
Inliner::handleInclude(char* inc_str)
{
	std::string str{inc_str};
	std::string path = str.substr(1, str.rfind(inc_str[0] == '"' ? '"' : '>') - 1);
	include(inc_str[0] == '<', path);
}

void
Inliner::include(bool external, std::string& path)
{
	flow("including: %d %s", external, path.c_str());

	std::string include_path;

	auto&& co = m_pl.m_co;

	if(!external)
	{
		auto&& cur_file = m_pl.m_ssc.top();
		if(cur_file->getIncludeDir()->existsRelativeFile(path))
		{
			include_path = cur_file->getIncludeDir()->getRelativePath(path);
			goto inc;
		}

		for(auto&& dir : co.include_quote_dirs)
		{
			if(dir->existsRelativeFile(path))
			{
				include_path = dir->getRelativePath(path);
				goto inc;
			}
		}
	}

	for(auto&& dir : co.include_dirs)
	{
		if(dir->existsRelativeFile(path))
		{
			include_path = dir->getRelativePath(path);
			goto inc;
		}
	}

	for(auto&& dir : co.include_system_dirs)
	{
		if(dir->existsRelativeFile(path))
		{
			include_path = dir->getRelativePath(path);
			goto inc;
		}
	}

	for(auto&& dir : co.include_after_dirs)
	{
		if(dir->existsRelativeFile(path))
		{
			include_path = dir->getRelativePath(path);
			goto inc;
		}
	}

	syncBody();
	// clang-format off
	m_pl.m_dq.emplace(
		m_loc_body,
		m_domain,
		relog::service::logging::LogLevel::CRITICAL,
		"included file not found",
		RELOG_EXIT_ERR_INLINER_INCLUDE
	);
	// clang-format on

inc:
	try
	{
		m_pl.m_ssc.openPush(include_path.c_str());
		yypush_buffer_state(yy_create_buffer(m_pl.m_ssc.top()->getReadstream(), YY_BUF_SIZE));
		setupDecanter();
	}
	catch(const std::exception& e)
	{
		syncBody();
		// clang-format off
		m_pl.m_dq.emplace(
			m_loc_body,
			m_domain,
			relog::service::logging::LogLevel::CRITICAL,
			std::format("include error: {}", e.what()),
			RELOG_EXIT_ERR_INLINER_INCLUDE
		);
		// clang-format on
	}
}

Inliner::FunctionLikeMacro::FunctionLikeMacro(std::vector<std::string> arg_names_, std::string repl_) : m_arg_names(std::move(arg_names_)), m_repl(repl_) {}

bool
Inliner::checkMacroExists(std::string& name)
{
	if(macroExists(name))
	{
		std::string err = "attempted to redefine existing macro: ";
		err.append(name);
		LexerError(err.c_str());

		return true;
	}

	return false;
}

bool
Inliner::macroExists(std::string& name)
{
	return m_object_like_macros.count(name) > 0 || m_function_like_macros.count(name) > 0;
}

void
Inliner::handleDefineObjectLike()
{
	if(checkMacroExists(m_construct_macro->m_name))
	{
		m_construct_macro = nullptr;
		return;
	}

	define(m_construct_macro->m_name, m_construct_macro->m_repl);

	m_construct_macro = nullptr;
}

void
Inliner::handleDefineFunctionLike()
{
	if(checkMacroExists(m_construct_macro->m_name))
	{
		m_construct_macro = nullptr;
		return;
	}

	define(m_construct_macro->m_name, m_construct_macro->m_args, m_construct_macro->m_repl);

	m_construct_macro = nullptr;
}

void
Inliner::define(std::string& name, std::string& replacement)
{
	flow("defining object-like macro: %s -> '%s'", m_construct_macro->m_name.c_str(), m_construct_macro->m_repl.c_str());

	m_object_like_macros[std::move(name)] = std::move(replacement);
}

void
Inliner::define(std::string& name, std::vector<std::string>& arguments, std::string& replacement)
{
	flow("defining function-like macro: %s -> '%s'", name.c_str(), replacement.c_str());
	for(std::string arg : arguments)
		flow("function-like macro argument: %s", arg.c_str());

	std::unique_ptr<FunctionLikeMacro> flmacro = std::make_unique<FunctionLikeMacro>(std::move(arguments), std::move(replacement));
	m_function_like_macros[std::move(name)] = std::move(flmacro);
}

void
Inliner::handleUndefine(char* name_str)
{
	std::string name{name_str};

	if(!undefine(name))
		error("attempted to undefine macro that was not previously defined: %s", name_str);
}

bool
Inliner::undefine(std::string& name)
{
	if(m_object_like_macros.count(name) > 0)
	{
		flow("undefining object-like macro: %s", name.c_str());
		m_object_like_macros.erase(name);

		return true;
	}
	else if(m_function_like_macros.count(name) > 0)
	{
		flow("undefining function-like macro: %s", name.c_str());
		m_function_like_macros.erase(name);

		return true;
	}

	return false;
}

Inliner::ExpandMacroArg::ExpandMacroArg(std::string& value_) : m_value(value_) {}

void
Inliner::ExpandMacroArgPlain::admit(IExpandMacroArgVisitor& visitor)
{
	visitor.visit(*this);
}

void
Inliner::ExpandMacroArgCall::admit(IExpandMacroArgVisitor& visitor)
{
	visitor.visit(*this);
}

Inliner::ExpandMacroArgPrintVisitor::ExpandMacroArgPrintVisitor(relog::service::logging::Loggerf& l_) : m_l(l_) {}

void
Inliner::ExpandMacroArgPrintVisitor::visit(ExpandMacroArgPlain& arg)
{
	flow("plain arg: %s", arg.m_value.c_str());
}

void
Inliner::ExpandMacroArgPrintVisitor::visit(ExpandMacroArgCall& arg)
{
	flow("call arg: %s", arg.m_value.c_str());

	for(auto&& child_arg : arg.m_args)
		child_arg->admit(*this);

	flow("end call arg: %s", arg.m_value.c_str());
}

Inliner::ExpandMacroArgExpandVisitor::ExpandMacroArgExpandVisitor(Inliner& i_, relog::service::logging::Loggerf& l_) : m_i(i_), m_l(l_) {}

void
Inliner::ExpandMacroArgExpandVisitor::visit(ExpandMacroArgPlain& arg)
{
	arg.m_replacement = arg.m_value;

	std::unordered_map<std::string, int> expanded;
	while(true)
	{
		if(!m_i.expandObjectLikeOnce(arg.m_replacement, expanded))
			break;
	}
}

void
Inliner::ExpandMacroArgExpandVisitor::visit(ExpandMacroArgCall& arg)
{
	// does not need to visit children
	// because it will be done by Inliner::expand

	ExpandMacroArgCall* p = &arg;
	auto ptr = std::unique_ptr<ExpandMacroArgCall>{p};
	m_i.expand(arg.m_value, ptr);
	ptr.release();
}

void
Inliner::ExpandMacroStatus::pushArgCall(const char* val)
{
	std::string val_str = val;
	ExpandMacroArgCall* arg = new ExpandMacroArgCall{val_str};
	std::unique_ptr<ExpandMacroArg> arg_ptr = std::unique_ptr<ExpandMacroArg>{reinterpret_cast<ExpandMacroArg*>(arg)};
	m_arg_stack.push(std::move(arg_ptr));
}

void
Inliner::ExpandMacroStatus::pushArgPlain(const char* val)
{
	std::string val_str = val;
	ExpandMacroArgPlain* arg = new ExpandMacroArgPlain{val_str};
	std::unique_ptr<ExpandMacroArg> arg_ptr = std::unique_ptr<ExpandMacroArg>{reinterpret_cast<ExpandMacroArg*>(arg)};
	m_arg_stack.push(std::move(arg_ptr));
}

void
Inliner::ExpandMacroStatus::popPushBack()
{
	std::unique_ptr<ExpandMacroArg> arg = std::move(m_arg_stack.top());
	m_arg_stack.pop();

	if(m_arg_stack.empty())
		m_arg_root->m_args.push_back(std::move(arg));
	else
	{
		// all arguments on the stack except for the last one are always calls by definition
		ExpandMacroArgCall* parent = reinterpret_cast<ExpandMacroArgCall*>(m_arg_stack.top().get());
		parent->m_args.push_back(std::move(arg));
	}
}

void
Inliner::handleExpandObjectLike()
{
	std::string expansion = expand(m_expand_macro->m_name);

	pushString(expansion);

	m_expand_macro = nullptr;
}

void
Inliner::handleExpandFunctionLike()
{
	std::string expansion = expand(m_expand_macro->m_name, m_expand_macro->m_arg_root);

	pushString(expansion);

	m_expand_macro = nullptr;
}

std::string
Inliner::expand(std::string& name)
{
	flow("expanding object-like macro: %s", name.c_str());
	return m_object_like_macros[name];
}

std::string
Inliner::expand(std::string& name, std::unique_ptr<ExpandMacroArgCall>& arg_root)
{
	std::unique_ptr<FunctionLikeMacro>& macro = m_function_like_macros[name];

	flow("expanding function-like macro: %s", name.c_str());
	ExpandMacroArgPrintVisitor vp{m_l};
	arg_root->admit(vp);

	int required_arg_count = macro->m_arg_names.size();
	int arg_count = arg_root->m_args.size();

	if(arg_count != required_arg_count)
	{
		error("error expanding macro '%s': requires %d arguments, provided %d", name.c_str(), required_arg_count, arg_count);
		return "";
	}

	// TODO(Gleb Salmanov): Stringification and prescan

	ExpandMacroArgExpandVisitor ve{*this, m_l};
	for(auto&& arg : arg_root->m_args)
		arg->admit(ve);

	std::string& repl = arg_root->m_replacement;
	repl = macro->m_repl;

	for(int arg = 0; arg < arg_count; arg++)
	{
		std::string& arg_name = macro->m_arg_names[arg];
		std::string& arg_replacement = arg_root->m_args[arg]->m_replacement;

		replaceAllIdOccurences(repl, arg_name, arg_replacement);
	}

	return repl;
}

bool
Inliner::expandObjectLikeOnce(std::string& str, std::unordered_map<std::string, int>& expanded)
{
	for(auto& name_ref : std::views::keys(m_object_like_macros))
	{
		std::string& name = const_cast<std::string&>(name_ref);

		if(replaceAllIdOccurences(str, name, m_object_like_macros[name]))
		{
			if(expanded.count(name) > 0)
				expanded[name] += 1;
			else
				expanded[name] = 1;

			if(expanded[name] >= RELOG_INLINER_WARN_BUFFER_STACK_SIZE)
			{
				warning("max stack size approaching: %d", RELOG_INLINER_MAX_BUFFER_STACK_SIZE - expanded[name]);
				if(expanded[name] >= RELOG_INLINER_MAX_BUFFER_STACK_SIZE)
				{
					LexerError("max stack size reached");
					return false;
				}
			}

			return true;
		}
	}

	return false;
}

inline bool
Inliner::replaceAllIdOccurences(std::string& in, std::string& of, std::string& with)
{
	bool replaced = false;

	char validator;
	bool valid;

	size_t pos = 0;
	while((pos = in.find(of, pos)) != std::string::npos)
	{
		valid = true;
		validator = in[pos + of.length()];

		if(validator > 'a' && validator < 'z')
			valid = false;
		else if(validator > 'A' && validator < 'Z')
			valid = false;
		else if(validator > '0' && validator < '9')
			valid = false;
		else if(validator == '_')
			valid = false;

		if(valid)
		{
			in.replace(pos, of.length(), with);
			pos += with.length();
			replaced = true;
		}
		else
		{
			pos += of.length();
			continue;
		}
	}

	return replaced;
}

void
Inliner::handleIfDefined(char* name_str, bool inverse)
{
	std::string name{name_str};

	ifDefined(name, inverse);
}

void
Inliner::handleElifDefined(char* name_str, bool inverse)
{
	std::string name{name_str};

	elifDefined(name, inverse);
}

void
Inliner::handleElseDirective()
{
	elseDirective();
}

void
Inliner::handleEndif()
{
	endif();
}

void
Inliner::ifDefined(std::string& name, bool inverse)
{
	flow("handling if%sdef: %s", inverse ? "n" : "", name.c_str());

	std::unique_ptr<ConditionalCompilationStatus> status = std::make_unique<ConditionalCompilationStatus>();

	matchUpdateCcs(status, name, inverse);

	m_ccs_stack.push(std::move(status));
}

void
Inliner::elifDefined(std::string& name, bool inverse)
{
	flow("handling elif%sdef: %s", inverse ? "n" : "", name.c_str());

	std::unique_ptr<ConditionalCompilationStatus>& status = m_ccs_stack.top();

	status->m_inside_match = false;

	matchUpdateCcs(status, name, inverse);
}

void
Inliner::elseDirective()
{
	flow("handling else");

	std::unique_ptr<ConditionalCompilationStatus>& status = m_ccs_stack.top();

	status->m_inside_match = false;

	if(!status->m_matched)
	{
		// not setting status->matched, so technically elses can be chained
		status->m_inside_match = true;
	}
}

void
Inliner::endif()
{
	flow("handling endif");

	m_ccs_stack.pop();
}

void
Inliner::matchUpdateCcs(std::unique_ptr<ConditionalCompilationStatus>& status, std::string& name, bool inverse)
{
	if(!status->m_matched)
	{
		bool match = macroExists(name);
		match = inverse ? !match : match;

		if(match)
		{
			status->m_inside_match = true;
			status->m_matched = true;
		}
	}
}

bool
Inliner::ccAllowsComp()
{
	if(m_ccs_stack.empty())
		return true;

	if(m_ccs_stack.top()->m_inside_match)
		return true;

	return false;
}

void
Inliner::pushString(std::string& str)
{
	std::unique_ptr<std::istringstream> str_stream = std::make_unique<std::istringstream>(str);
	yy_buffer_state* buffer = yy_create_buffer(str_stream.get(), YY_BUF_SIZE);

	m_streams.push(std::move(str_stream));
	yypush_buffer_state(buffer);

	if(m_streams.size() >= RELOG_INLINER_WARN_BUFFER_STACK_SIZE)
	{
		warning("max stack size approaching: %lu", RELOG_INLINER_MAX_BUFFER_STACK_SIZE - m_streams.size());
		if(m_streams.size() >= RELOG_INLINER_MAX_BUFFER_STACK_SIZE)
		{
			LexerError("max stack size reached");
			return;
		}
	}

	std::string str_mod = str;
	relogstd::replace_occurences(str_mod, "\n", "\\n");
	flow("pushed string to streams: %s", str_mod.c_str());

	// lock location advance while expanding macros
	m_loc_head->advance_lock = true;
}

} // namespace relog::pipeline::inliner
